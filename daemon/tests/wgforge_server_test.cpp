#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "endpoint_notfound.hpp"
#include "http_test_fakes.hpp"
#include "peer_controller.h"
#include "request_handler.h"
#include "wireguard_interface_controller.h"

namespace WgForge::Tests {
namespace {
constexpr auto publicKey = "fjN3Fo4kOq06ANkGVK4bbP95AuwCzSljMlWNCHgFgjI=";
constexpr auto privateKey = "HmbQabY5r8yE2H39dHM/SkvKv1ag5OD5MQmm5VYyEH8=";
constexpr auto encodedKey = "fjN3Fo4kOq06ANkGVK4bbP95AuwCzSljMlWNCHgFgjI%3D";
constexpr auto createBody = R"({"allowedIps":["192.168.1.0/24"],"persistentKeepalive":25})";
using Response = http::response<http::string_body>;

struct Endpoint {
  http::verb method;
  std::string path;
  std::string parameter;
};
const std::vector<Endpoint> endpoints{
    {http::verb::get, "/interface", ""},
    {http::verb::patch, "/interface", ""},
    {http::verb::get, "/peers", ""},
    {http::verb::get, "/peer", "publicKey"},
    {http::verb::post, "/peer", ""},
    {http::verb::patch, "/peer", "publicKey"},
    {http::verb::delete_, "/peer", "publicKey"},
    {http::verb::patch, "/peer/rotate", "oldPublicKey"},
    {http::verb::get, "/peer/config", "publicKey"},
};

struct HttpFixture {
  std::shared_ptr<FakePeerService> peers = std::make_shared<FakePeerService>();
  std::shared_ptr<FakeInterfaceService> iface = std::make_shared<FakeInterfaceService>();
  std::shared_ptr<RecordingLogger> logger = std::make_shared<RecordingLogger>();
  std::shared_ptr<FakeLocalizer> localizer = std::make_shared<FakeLocalizer>();
  // The controller requires a concrete ConfigManager, but never uses it in
  // these routes. Its default constructor does not open a file.
  std::shared_ptr<ConfigManager> config = std::make_shared<ConfigManager>();
  std::shared_ptr<PeerController> peerController =
      std::make_shared<PeerController>(peers, logger, localizer);
  std::shared_ptr<WireguardInterfaceController> ifaceController =
      std::make_shared<WireguardInterfaceController>(logger, config, iface);
  RequestHandler handler;

  HttpFixture() {
    Peer peer{};
    peer.id = 7;
    peer.public_key = publicKey;
    peer.preshared_key = privateKey;
    peer.status = Peer::Status::Active;
    peer.tunnel_address = "10.0.0.2/32";
    peer.persistent_keepalive = 25;
    peer.description = "Test phone";
    peer.created_at = "2026-09-25T10:06:00Z";
    peer.allowed_ips = std::vector<std::string>{"192.168.1.0/24"};
    peers->peer = peer;
    peers->peers = std::vector<Peer>{peer};
    peers->create_response = {publicKey, privateKey, privateKey, "10.0.0.2/32"};
    peers->rotate_response = {privateKey, publicKey};
    peers->config = "[Interface]\nPrivateKey=<PRIVATE_KEY>\nAddress=10.0.0.2/32\n"
                    "[Peer]\nEndpoint=203.0.113.50:51820\n";
    iface->info = {"wg0", true, 51820, "10.0.0.1", publicKey, privateKey};
    handler.bind_route(http::verb::get, "/peer", peerController, &PeerController::getPeer);
    handler.bind_route(http::verb::get, "/peers", peerController, &PeerController::getAllPeers);
    handler.bind_route(http::verb::post, "/peer", peerController, &PeerController::createPeer);
    handler.bind_route(http::verb::patch, "/peer", peerController, &PeerController::updatePeer);
    handler.bind_route(http::verb::delete_, "/peer", peerController, &PeerController::deletePeer);
    handler.bind_route(http::verb::patch, "/peer/rotate", peerController, &PeerController::rotatePeerKey);
    handler.bind_route(http::verb::get, "/peer/config", peerController, &PeerController::getPeersConfig);
    handler.bind_route(http::verb::get, "/interface", ifaceController, &WireguardInterfaceController::getInfo);
    handler.bind_route(http::verb::patch, "/interface", ifaceController, &WireguardInterfaceController::updateConfig);
  }

  Response request(http::verb method, const std::string& target, std::string body = "{}",
                   const std::string& language = "ru-RU, en;q=0.5") {
    http::request<http::string_body> req{method, target, 11};
    req.set(http::field::content_type, "application/json");
    req.set(http::field::accept_language, language);
    req.body() = std::move(body);
    req.prepare_payload();
    Response res;
    logger->errors.clear();
    handler.handle_request(req, res);
    UNSCOPED_INFO("HTTP response body: " << res.body());
    for (const auto& error : logger->errors) {
      UNSCOPED_INFO("Daemon error: " << error);
    }
    return res;
  }

  static std::string target(const Endpoint& endpoint) {
    return endpoint.path + (endpoint.parameter.empty() ? "" : "?" + endpoint.parameter + "=" + encodedKey);
  }
};

json::object jsonBody(const Response& res) {
  REQUIRE(res[http::field::content_type] == "application/json");
  auto value = json::parse(res.body());
  REQUIRE(value.is_object());
  return value.as_object();
}

void checkError(const Response& res, http::status status) {
  REQUIRE(res.result() == status);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  REQUIRE(body.contains("error"));
  CHECK(body.at("error").is_string());
}
} // namespace

TEST_CASE_METHOD(HttpFixture, "GET /interface returns interface details", "[http][interface]") {
  auto res = request(http::verb::get, "/interface");
  REQUIRE(res.result() == http::status::ok);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  CHECK(body.at("ifaceName") == "wg0");
  CHECK(body.at("isUp") == true);
  CHECK(body.at("listenPort") == 51820);
  // Existing DTO uses address, whereas YAML calls this ipAddress.
  CHECK(body.at("address") == "10.0.0.1");
  CHECK(body.at("publicKey") == publicKey);
  CHECK(body.at("privateKey") == privateKey);
  CHECK(iface->get_info_calls == 1);
  CHECK_FALSE(config->isOpen());
}

TEST_CASE_METHOD(HttpFixture, "PATCH /interface accepts empty update", "[http][interface]") {
  auto res = request(http::verb::patch, "/interface");
  REQUIRE(res.result() == http::status::no_content);
  CHECK(res.body().empty());
  REQUIRE(iface->last_update.has_value());
  CHECK_FALSE(iface->last_update->address);
  CHECK(iface->update_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "PATCH /interface validates input before service", "[http][interface][negative]") {
  const auto body = GENERATE("{", R"({"address":"invalid"})", R"({"privateKey":"bad"})",
                             R"({"listenPort":-1})");
  checkError(request(http::verb::patch, "/interface", body), http::status::bad_request);
  CHECK(iface->update_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "PATCH /interface forwards a valid listen port", "[http][interface]") {
  const auto res = request(http::verb::patch, "/interface", R"({"listenPort":51821})");
  REQUIRE(res.result() == http::status::no_content);
  CHECK(res.body().empty());
  REQUIRE(iface->last_update);
  CHECK(iface->last_update->listen_port == 51821);
  CHECK_FALSE(iface->last_update->address);
  CHECK(iface->update_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "GET /peers returns peer array", "[http][peer]") {
  SECTION("populated") {
    auto res = request(http::verb::get, "/peers");
    REQUIRE(res.result() == http::status::ok);
    auto body = jsonBody(res);
    CAPTURE(res.body());
    REQUIRE(body.at("peers").is_array());
    REQUIRE(body.at("peers").as_array().size() == 1);
    auto& peer = body.at("peers").as_array()[0].as_object();
    CHECK(peer.at("id") == 7);
    CHECK(peer.at("publicKey") == publicKey);
    CHECK(peer.at("persistentKeepalive") == 25);
    CHECK(peer.at("tunnelAddress") == "10.0.0.2/32");
    CHECK(peer.at("allowedIps").as_array().size() == 1);
    CHECK_FALSE(peer.contains("privateKey"));
  }
  SECTION("empty list") {
    peers->peers = std::vector<Peer>{};
    auto res = request(http::verb::get, "/peers");
    REQUIRE(res.result() == http::status::ok);
    CHECK(jsonBody(res).at("peers").as_array().empty());
  }
  CHECK(peers->get_all_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "GET /peers preserves distinct records and their order", "[http][peer]") {
  auto second = *peers->peer;
  second.id = 42;
  second.description = "Second device";
  peers->peers->push_back(second);

  const auto res = request(http::verb::get, "/peers");
  REQUIRE(res.result() == http::status::ok);
  const auto body = jsonBody(res);
  CAPTURE(res.body());
  const auto& records = body.at("peers").as_array();
  REQUIRE(records.size() == 2);
  CHECK(records[0].as_object().at("id") == 7);
  CHECK(records[1].as_object().at("id") == 42);
  CHECK(records[1].as_object().at("description") == "Second device");
  CHECK(peers->get_all_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "GET /peer decodes public key and serializes peer", "[http][peer]") {
  auto res = request(http::verb::get, std::string("/peer?publicKey=") + encodedKey);
  REQUIRE(res.result() == http::status::ok);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  CHECK(body.at("id") == 7);
  CHECK(body.at("publicKey") == publicKey);
  CHECK(body.at("tunnelAddress") == "10.0.0.2/32");
  CHECK(body.at("description") == "Test phone");
  CHECK_FALSE(body.contains("privateKey"));
  CHECK(peers->last_public_key == publicKey);
  CHECK(peers->get_by_public_key_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "POST /peer creates peer and returns keys exactly", "[http][peer]") {
  auto res = request(http::verb::post, "/peer", createBody);
  REQUIRE(res.result() == http::status::created);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  CHECK(body.at("publicKey") == publicKey);
  CHECK(body.at("privateKey") == privateKey);
  CHECK(body.at("presharedKey") == privateKey);
  CHECK(body.at("tunnelAddress") == "10.0.0.2/32");
  REQUIRE(peers->last_create);
  CHECK(peers->last_create->generate_preshared_key);
  CHECK(peers->last_create->persistent_keepalive == 25);
  CHECK(peers->last_create->allowed_ips == std::vector<std::string>{"192.168.1.0/24"});
  CHECK(peers->create_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "POST /peer rejects invalid DTO input", "[http][peer][negative]") {
  auto body = GENERATE("{}", R"({"persistentKeepalive":0,"allowedIps":[]})",
                       R"({"persistentKeepalive":65536,"allowedIps":[]})",
                       R"({"persistentKeepalive":25})",
                       R"({"persistentKeepalive":25,"allowedIps":["bad"]})",
                       R"({"persistentKeepalive":25,"allowedIps":false})");
  checkError(request(http::verb::post, "/peer", body), http::status::bad_request);
  CHECK(peers->create_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "PATCH /peer forwards partial and empty updates", "[http][peer]") {
  std::string body = "{}";
  SECTION("empty") {}
  SECTION("partial") { body = R"({"description":"Tablet","persistentKeepalive":15,"addAllowedIps":["10.0.1.0/24"],"removeAllowedIps":["192.168.1.0/24"]})"; }
  auto res = request(http::verb::patch, std::string("/peer?publicKey=") + encodedKey, body);
  REQUIRE(res.result() == http::status::ok);
  CHECK(res.body().empty());
  REQUIRE(peers->last_update);
  CHECK(peers->last_update->public_key == publicKey);
  if (body != "{}") {
    CHECK(peers->last_update->description == "Tablet");
    CHECK(peers->last_update->persistent_keepalive == 15);
    REQUIRE(peers->last_update->add_allowed_ips);
    CHECK(peers->last_update->add_allowed_ips->at(0) == "10.0.1.0/24");
    REQUIRE(peers->last_update->remove_allowed_ips);
    CHECK(*peers->last_update->remove_allowed_ips == std::vector<std::string>{"192.168.1.0/24"});
  } else {
    CHECK_FALSE(peers->last_update->description);
    CHECK_FALSE(peers->last_update->persistent_keepalive);
    CHECK_FALSE(peers->last_update->add_allowed_ips);
    CHECK_FALSE(peers->last_update->remove_allowed_ips);
  }
  CHECK(peers->update_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "PATCH /peer rejects invalid fields", "[http][peer][negative]") {
  auto body = GENERATE(R"({"persistentKeepalive":0})", R"({"presharedKey":"bad"})",
                       R"({"addAllowedIps":["bad"]})",
                       R"({"removeAllowedIps":["bad"]})");
  checkError(request(http::verb::patch, std::string("/peer?publicKey=") + encodedKey, body), http::status::bad_request);
  CHECK(peers->update_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "DELETE /peer soft deletes selected peer", "[http][peer]") {
  auto res = request(http::verb::delete_, std::string("/peer?publicKey=") + encodedKey);
  REQUIRE(res.result() == http::status::no_content);
  CHECK(res.body().empty());
  CHECK(peers->soft_delete_calls == 1);
  CHECK(peers->last_key == 7);
  CHECK(peers->hard_delete_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "PATCH /peer/rotate returns new keypair", "[http][peer]") {
  auto res = request(http::verb::patch, std::string("/peer/rotate?oldPublicKey=") + encodedKey);
  REQUIRE(res.result() == http::status::ok);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  CHECK(body.at("publicKey") == publicKey);
  CHECK(body.at("privateKey") == privateKey);
  REQUIRE(peers->last_rotate);
  CHECK(peers->last_rotate->old_key == publicKey);
  CHECK(peers->rotate_calls == 1);
}

TEST_CASE_METHOD(HttpFixture, "GET /peer/config wraps configuration text", "[http][peer]") {
  std::string suffix;
  SECTION("default endpoint") {}
  SECTION("override endpoint") { suffix = "&publicEndpoint=203.0.113.50:51820"; }
  auto res = request(http::verb::get, std::string("/peer/config?publicKey=") + encodedKey + suffix);
  REQUIRE(res.result() == http::status::ok);
  auto body = jsonBody(res);
  CAPTURE(res.body());
  CHECK(body.at("config").as_string() == peers->config);
  CHECK(body.at("config").as_string().find("PrivateKey=<PRIVATE_KEY>") != json::string::npos);
  CHECK(peers->config_calls == 1);
  CHECK(peers->last_config_public_key == publicKey);
  if (suffix.empty()) {
    CHECK_FALSE(peers->last_config_public_endpoint);
  } else {
    REQUIRE(peers->last_config_public_endpoint);
    CHECK(*peers->last_config_public_endpoint == "203.0.113.50:51820");
  }
}

TEST_CASE_METHOD(HttpFixture, "GET /peer/config rejects malformed endpoint override", "[http][negative]") {
  auto res = request(http::verb::get, std::string("/peer/config?publicKey=") + encodedKey +
                     "&publicEndpoint=invalid");
  checkError(res, http::status::bad_request);
  CHECK(peers->config_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Key query endpoints reject missing empty and invalid keys", "[http][negative]") {
  const auto index = GENERATE(3, 5, 6, 7, 8);
  const auto query = GENERATE(0, 1, 2, 3);
  auto endpoint = endpoints.at(index);
  std::string target = endpoint.path;
  if (query == 1) target += "?" + endpoint.parameter + "=";
  if (query == 2) target += "?" + endpoint.parameter + "=not-a-key";
  if (query == 3) target += "?wrongKey=" + std::string(encodedKey);
  CAPTURE(target, index);
  checkError(request(endpoint.method, target), http::status::bad_request);
  CHECK(localizer->last_language == "ru-RU, en;q=0.5");
  CHECK(peers->get_by_public_key_calls == 0);
  CHECK(peers->update_calls == 0);
  CHECK(peers->soft_delete_calls == 0);
  CHECK(peers->rotate_calls == 0);
  CHECK(peers->config_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Peer routes propagate not found", "[http][negative]") {
  const auto index = GENERATE(3, 6, 7, 8);
  auto endpoint = endpoints.at(index);
  peers->peer.reset();
  if (index == 7) peers->rotate_failure = std::make_exception_ptr(EndpointNotFound(ServerErrorCode::PEER_NOT_FOUND));
  if (index == 8) peers->config_failure = std::make_exception_ptr(EndpointNotFound(ServerErrorCode::PEER_NOT_FOUND));
  checkError(request(endpoint.method, target(endpoint)), http::status::not_found);
  CHECK(peers->soft_delete_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "DELETE /peer stops after a failed lookup", "[http][peer][negative]") {
  peers->get_by_public_key_failure = std::make_exception_ptr(std::runtime_error("lookup failed"));
  const auto res = request(http::verb::delete_, std::string("/peer?publicKey=") + encodedKey);
  REQUIRE(res.result() == http::status::internal_server_error);
  CHECK(peers->get_by_public_key_calls == 1);
  CHECK(peers->soft_delete_calls == 0);
  CHECK(peers->hard_delete_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Peer errors localize each request independently", "[http][peer][localization]") {
  const auto first = request(http::verb::get, "/peer?publicKey=bad", "{}", "ru-RU");
  checkError(first, http::status::bad_request);
  REQUIRE(localizer->last_code);
  const auto code = *localizer->last_code;
  CHECK(localizer->last_language == "ru-RU");
  CHECK(jsonBody(first).at("error").as_string() == serverErrorCodeToString(code));
  const auto calls = localizer->calls;

  const auto second = request(http::verb::get, "/peer?publicKey=bad", "{}", "en-US");
  checkError(second, http::status::bad_request);
  CHECK(localizer->last_code == code);
  CHECK(localizer->last_language == "en-US");
  CHECK(localizer->calls == calls + 1);
  CHECK(jsonBody(second).at("error").as_string() == serverErrorCodeToString(code));
  CHECK(peers->get_by_public_key_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Router dispatches a known path with unrelated query parameters", "[http][routing]") {
  const auto res = request(http::verb::get, std::string("/peer?unused=1&publicKey=") + encodedKey);
  REQUIRE(res.result() == http::status::ok);
  CHECK(peers->get_by_public_key_calls == 1);
  CHECK(peers->last_public_key == publicKey);
  CHECK(peers->get_all_calls == 0);
  CHECK(iface->get_info_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Router does not dispatch a prefix of a registered path", "[http][routing][negative]") {
  const auto res = request(http::verb::get, "/peer/config-extra");
  REQUIRE(res.result() == http::status::not_found);
  CHECK(peers->get_by_public_key_calls == 0);
  CHECK(peers->config_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Every endpoint maps service runtime errors to 500", "[http][negative]") {
  const auto index = GENERATE(0, 1, 2, 3, 4, 5, 6, 7, 8);
  auto endpoint = endpoints.at(index);
  peers->failure = std::make_exception_ptr(std::runtime_error("service failure"));
  iface->failure = peers->failure;
  auto res = request(endpoint.method, target(endpoint), index == 4 ? createBody : "{}");
  CAPTURE(index);
  CHECK(res.result() == http::status::internal_server_error);
}

TEST_CASE_METHOD(HttpFixture, "Service argument errors are translated into 400", "[http][negative]") {
  const auto index = GENERATE(1, 4, 5, 7, 8);
  auto endpoint = endpoints.at(index);
  peers->failure = std::make_exception_ptr(EndpointInvalidArgument(ServerErrorCode::INVALID_ALLOWED_IP));
  iface->failure = peers->failure;
  checkError(request(endpoint.method, target(endpoint), index == 4 ? createBody : "{}"), http::status::bad_request);
}

TEST_CASE_METHOD(HttpFixture, "Malformed peer JSON produces 400", "[http][deviation]") {
  const auto method = GENERATE(http::verb::post, http::verb::patch);
  const auto body = GENERATE("{", "not json", "[]");
  auto res = request(method, std::string("/peer?publicKey=") + encodedKey, body);
  CHECK(res.result() == http::status::bad_request);
  CHECK(peers->create_calls == 0);
  CHECK(peers->update_calls == 0);
}

TEST_CASE_METHOD(HttpFixture, "Router returns 404 for unsupported methods and unknown routes", "[http][deviation]") {
  auto path = GENERATE("/interface", "/peers", "/peer", "/peer/rotate", "/peer/config", "/unknown");
  auto res = request(http::verb::put, path);
  CHECK(res.result() == http::status::not_found);
  CHECK(res.body() == std::string("Route is not found: ") + path);
}

TEST_CASE_METHOD(HttpFixture, "Optional fields with incorrect types are rejected", "[http][negative]") {
  SECTION("interface listenPort") {
    auto res = request(http::verb::patch, "/interface", R"({"listenPort":"bad"})");
    checkError(res, http::status::bad_request);
    CHECK(iface->update_calls == 0);
  }
  SECTION("peer description") {
    auto res = request(http::verb::patch, std::string("/peer?publicKey=") + encodedKey,
                       R"({"description":15})");
    checkError(res, http::status::bad_request);
    CHECK(peers->update_calls == 0);
  }
}

TEST_CASE("Real WireGuard validators reject malformed keys", "[http][validation]") {
  CHECK(WgKey::validateB64StringKey(publicKey));
  CHECK_FALSE(WgKey::validateB64StringKey(""));
  CHECK_FALSE(WgKey::validateB64StringKey("bad"));
  CHECK_FALSE(WgKey::validateB64StringKey(std::string(44, '!')));
  CHECK(WgAllowedIP::validate("10.0.0.1/24"));
  CHECK_FALSE(WgAllowedIP::validate("not-a-cidr"));
}
} // namespace WgForge::Tests
