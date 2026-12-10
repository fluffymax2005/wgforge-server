#ifndef WGFORGE_HTTP_TEST_FAKES_HPP
#define WGFORGE_HTTP_TEST_FAKES_HPP

#include <exception>
#include <future>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "iinterfaceservice.h"
#include "ilocalizer.hpp"
#include "ilogger.h"
#include "ipeerservice.h"

namespace WgForge::Tests {

// No worker threads: the same exception is observed by future::get() as with
// the asynchronous production service. A per-method failure overrides failure.
template<typename T>
std::future<T> readyFuture(T value, std::exception_ptr failure = {}) {
  std::promise<T> promise;
  auto future = promise.get_future();
  if (failure)
    promise.set_exception(failure);
  else
    promise.set_value(std::move(value));
  return future;
}

inline std::future<void> readyFuture(std::exception_ptr failure = {}) {
  std::promise<void> promise;
  auto future = promise.get_future();
  if (failure)
    promise.set_exception(failure);
  else
    promise.set_value();
  return future;
}

class RecordingLogger final : public ILogger {
public:
  std::vector<std::string> errors;
  void info(const std::string&) override {}
  void error(const std::string& message) override { errors.push_back(message); }
  void warn(const std::string&) override {}
  void critical(const std::string&) override {}
};

class FakeLocalizer final : public ILocalizer {
public:
  mutable std::optional<ServerErrorCode> last_code;
  mutable std::string last_language;
  mutable std::string last_message;
  mutable std::size_t calls = 0;

  std::string getServerErrorMessage(ServerErrorCode code, std::string_view language,
                                    std::string_view message = "") const override {
    ++calls;
    last_code = code;
    last_language = language;
    last_message = message;
    return serverErrorCodeToString(code);
  }

protected:
  bool validateLocaleName(std::string_view) const override { return true; }
};

class FakePeerService final : public IPeerServiceAsync {
public:
  std::optional<Peer> peer;
  std::optional<std::vector<Peer>> peers;
  std::optional<AllowedIP> allowed_ip;
  std::optional<std::vector<AllowedIP>> allowed_ips;
  CreatePeerResponse create_response{};
  RotatePeerPublicKeyResponse rotate_response{};
  std::string config = "[Interface]\n";

  std::exception_ptr failure;
  std::exception_ptr get_peer_failure, get_by_public_key_failure, get_all_failure;
  std::exception_ptr create_failure, soft_delete_failure, hard_delete_failure;
  std::exception_ptr update_failure, get_allowed_ip_failure, get_all_allowed_ips_failure;
  std::exception_ptr add_allowed_ip_failure, add_allowed_ips_failure;
  std::exception_ptr soft_delete_allowed_ip_failure, soft_delete_allowed_ips_failure;
  std::exception_ptr rotate_failure, config_failure, revoke_failure;

  mutable std::size_t get_peer_calls = 0, get_by_public_key_calls = 0, get_all_calls = 0;
  std::size_t create_calls = 0, soft_delete_calls = 0, hard_delete_calls = 0;
  std::size_t update_calls = 0, rotate_calls = 0, config_calls = 0, revoke_calls = 0;
  mutable std::size_t get_allowed_ip_calls = 0, get_all_allowed_ips_calls = 0;
  std::size_t add_allowed_ip_calls = 0, add_allowed_ips_calls = 0;
  std::size_t soft_delete_allowed_ip_calls = 0, soft_delete_allowed_ips_calls = 0;

  mutable std::optional<Key> last_key;
  mutable std::string last_public_key;
  std::string last_allowed_ip;
  std::vector<std::string> last_allowed_ips;
  std::optional<CreatePeerRequest> last_create;
  std::optional<UpdatePeerPayload> last_update;
  std::optional<RotatePeerPublicKeyRequest> last_rotate;
  std::string last_config_public_key;
  std::optional<std::string> last_config_public_endpoint;

  std::future<std::optional<Peer>> getPeerAsync(const Key& key) const override {
    ++get_peer_calls;
    last_key = key;
    throw std::logic_error("Unexpected getPeerAsync call");
  }
  std::future<std::optional<Peer>> getPeerByPublicKey(std::string_view key) const override {
    ++get_by_public_key_calls;
    last_public_key = key;
    return readyFuture(peer, error(get_by_public_key_failure));
  }
  std::future<std::optional<std::vector<Peer>>> getAllAsync() const override {
    ++get_all_calls;
    return readyFuture(peers, error(get_all_failure));
  }
  std::future<CreatePeerResponse> createPeerAsync(const CreatePeerRequest& req) override {
    ++create_calls;
    last_create = req;
    return readyFuture(create_response, error(create_failure));
  }
  std::future<void> softDeleteAsync(const Key& key) override {
    ++soft_delete_calls;
    last_key = key;
    return readyFuture(error(soft_delete_failure));
  }
  std::future<void> hardDeleteAsync(const Key& key) override {
    ++hard_delete_calls;
    last_key = key;
    throw std::logic_error("Unexpected hardDeleteAsync call");
  }
  std::future<void> updateAsync(const UpdatePeerPayload& req) override {
    ++update_calls;
    last_update = req;
    return readyFuture(error(update_failure));
  }
  std::future<std::optional<AllowedIP>> getAllowedIP(const Key& key) const override {
    ++get_allowed_ip_calls;
    last_key = key;
    throw std::logic_error("Unexpected getAllowedIP call");
  }
  std::future<std::optional<std::vector<AllowedIP>>> getAllAllowedIPs(const Key& key) const override {
    ++get_all_allowed_ips_calls;
    last_key = key;
    throw std::logic_error("Unexpected getAllAllowedIPs call");
  }
  std::future<void> addAllowedIPAsync(const Key& key, std::string_view ip) override {
    ++add_allowed_ip_calls;
    last_key = key;
    last_allowed_ip = ip;
    throw std::logic_error("Unexpected addAllowedIPAsync call");
  }
  std::future<void> addAllowedIPsAsync(const Key& key, const std::vector<std::string>& ips) override {
    ++add_allowed_ips_calls;
    last_key = key;
    last_allowed_ips = ips;
    throw std::logic_error("Unexpected addAllowedIPsAsync call");
  }
  std::future<void> softDeleteAllowedIPAsync(const Key& key, std::string_view ip) override {
    ++soft_delete_allowed_ip_calls;
    last_key = key;
    last_allowed_ip = ip;
    throw std::logic_error("Unexpected softDeleteAllowedIPAsync call");
  }
  std::future<void> softDeleteAllowedIPsAsync(const Key& key,
                                            const std::vector<std::string>& ips) override {
    ++soft_delete_allowed_ips_calls;
    last_key = key;
    last_allowed_ips = ips;
    throw std::logic_error("Unexpected softDeleteAllowedIPsAsync call");
  }
  std::future<RotatePeerPublicKeyResponse> rotatePublicKeyAsync(
      const RotatePeerPublicKeyRequest& req) override {
    ++rotate_calls;
    last_rotate = req;
    return readyFuture(rotate_response, error(rotate_failure));
  }
  std::future<std::string> getPeerConfigAsync(const PeerConfigRequest& req) override {
    ++config_calls;
    last_config_public_key = req.public_key;
    last_config_public_endpoint = req.public_endpoint
        ? std::optional<std::string>{std::string(*req.public_endpoint)}
        : std::nullopt;
    return readyFuture(config, error(config_failure));
  }
  std::future<void> revokeExpiredPeers() override {
    ++revoke_calls;
    throw std::logic_error("Unexpected revokeExpiredPeers call");
  }

private:
  std::exception_ptr error(std::exception_ptr specific) const {
    return specific ? specific : failure;
  }
};

class FakeInterfaceService final : public IInterfaceService {
public:
  InterfaceInfoResponse info{"wg-test", true, 51820, "10.0.0.1/24", "", ""};
  std::exception_ptr failure, get_info_failure, update_failure;
  mutable std::size_t get_info_calls = 0;
  std::size_t update_calls = 0;
  std::optional<InterfaceUpdateRequest> last_update;

  InterfaceInfoResponse getInfo() const override {
    ++get_info_calls;
    auto error = get_info_failure ? get_info_failure : failure;
    if (error)
      std::rethrow_exception(error);
    return info;
  }
  void updateConfig(const InterfaceUpdateRequest& req) override {
    ++update_calls;
    last_update = req;
    auto error = update_failure ? update_failure : failure;
    if (error)
      std::rethrow_exception(error);
  }
};

}  // namespace WgForge::Tests

#endif  // WGFORGE_HTTP_TEST_FAKES_HPP
