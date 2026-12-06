/*
 * ilocalizer.hpp
 * wgforge-server — Backend to manage Wireguard
 * Copyright (C) 2026  Ledovskiy Maksim aka fluffymax2005
 * <santech_montage@mail.ru>
 *
 * This file is part of wgforge.
 *
 * wgforge-server is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * wgforge-server is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
* You should have received a copy of the GNU Lesser General Public
 * License along with wgforge-server. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef WGFORGE_ILOCALIZER_HPP
#define WGFORGE_ILOCALIZER_HPP


#include <cstdint>
#include <limits>
#include <string>
#include <string_view>

namespace WgForge {

using ServerErrorCodeType = uint16_t;

/**
 * HTTP server error codes. 
 */
enum class ServerErrorCode : ServerErrorCodeType {
  // General
  METHOD_NOT_ALLOWED,     ///< HTTP code: 405
  INTERNAL_SERVER_ERROR,  ///< HTTP code: 500
  BAD_REQUEST_URL,        ///< HTTP code: 400. Malformed url
  INVALID_JSON_PAYLOAD,   ///< HTTP code: 400. Invalid JSON payload
  INVALID_ARGUMENT_TYPE,  ///< HTTP code: 400. Invalid argument type of any of JSON fields

  // Peer errors
  PEER_NOT_FOUND,                 ///< HTTP code: 404. Requested peer is not found
  PUBLIC_KEY_REQUIRED,            ///< HTTP code: 400. Public key must be provided in body
  PUBLIC_KEY_QUERY_REQUIRED,      ///< HTTP code: 400. Public key must be provided via query
  INVALID_PUBLIC_KEY,             ///< HTTP code: 400. Malformed public key
  OLD_PUBLIC_KEY_QUERY_REQUIRED,  ///< HTTP code: 400. Public key must be provided via query
  INVALID_OLD_PUBLIC_KEY,         ///< HTTP code: 400. Malformed old public key
  INVALID_PERSISTENT_KEEPALIVE,  ///< HTTP code: 400. Invalid persistent keepalive. Must be in range [1; 65535]
  INVALID_ALLOWED_IP,         /// < HTTP code: 400. Malformed allowed ip
  INVALID_EXPIRED_AT_FORMAT,  ///< HTTP code: 400. Invalid timestamp provided. Required form: ISO 8601
  NO_PEERS_PRESENTED,         ///< HTTP code: 404. No peers are found
  INVALID_PRESHARED_KEY,      ///< HTTP code 400. Malformed preshared key
  INVALID_PEER_STATUS,        ///< HTTP code 400. Peer status is out of range of Peer::status
  INVALID_ADD_ALLOWEDIP,      ///< HTTP code 400. One or more "addAllowedIps" are invalid
  INVALID_REMOVE_ALLOWEDIP,         ///< HTTP code 400. One or more "removeAllowedIps" are invalid
  PARTICULAR_ALLOWED_IP_NOT_FOUND,  ///< HTTP code 404. Particular allowed ip not found

  // Interface errors
  INVALID_PRIVATE_KEY,      ///< HTTP code: 400. Malformed private key
  INVALID_LISTEN_ADDRESS,   ///< HTTP code: 400. Invalid listen address
  INVALID_PUBLIC_ENDPOINT,  ///< HTTP code: 400. Invalid public endpoint
  INVALID_LISTEN_PORT,  ///< HTTP code: 400. Invalid listen port. Port must be in range [1; 65535]
  NETWORK_CAPACITY_OUT_OF_RANGE,  ///< HTTP code: 500. No address of tunnel network are left
  ALLOWED_IP_NOT_FOUND,           ///< HTTP code: 404. Allowed ip not found
  ALLOWED_IP_NOT_PROVIDED,        ///< HTTP code: 400. Allowed ip must be supplied

  // General errors
  KEY_MISSING,                     ///< HTTP code: 400. Key is mandatory
  VALUE_MUST_BE_STRING,            ///< HTTP code: 400. Value by provided key must be string
  VALUE_MUST_BE_UNSIGNED_INTEGER,  ///< HTTP code: 400. Value by provided key must be unsigned integer
  VALUE_MUST_BE_SIGNED_INTEGER,    ///< HTTP code: 400. Value by provided key must be signed integer
  VALUE_MUST_BE_BOOL,              ///< HTTP code: 400. Value by provided key must be bool
  VALUE_MUST_BE_FLOAT,             ///< HTTP code: 400. Value by provided key must be float
  VALUE_MUST_BE_ARRAY              ///< HTTP code: 400. Value by provided key must be array
};

/**
 * Transform error code into string. Default instantation for all ILocalizer::serverErrorCodeToString children.
 * @param code error code
 * @retval human-readable error message
 */
inline std::string serverErrorCodeToString(ServerErrorCode code) {
  switch (code) {
  case ServerErrorCode::METHOD_NOT_ALLOWED           : return "Method not allowed";
  case ServerErrorCode::INTERNAL_SERVER_ERROR        : return "Internal server error";
  case ServerErrorCode::BAD_REQUEST_URL              : return "Bad request url";

  case ServerErrorCode::PEER_NOT_FOUND               : return "Peer not found";
  case ServerErrorCode::PUBLIC_KEY_REQUIRED          : return "Public key required";
  case ServerErrorCode::PUBLIC_KEY_QUERY_REQUIRED    : return "Public key via query required";
  case ServerErrorCode::INVALID_PUBLIC_KEY           : return "Invalid public key";
  case ServerErrorCode::OLD_PUBLIC_KEY_QUERY_REQUIRED: return "Old public key required via query";
  case ServerErrorCode::INVALID_OLD_PUBLIC_KEY       : return "Invalid old public key";
  case ServerErrorCode::INVALID_PERSISTENT_KEEPALIVE:
	return "Invalid perstistent keepalive. Must be in range [1; 65535]";
  case ServerErrorCode::INVALID_ALLOWED_IP: return "Malformed allowed ip";
  case ServerErrorCode::INVALID_EXPIRED_AT_FORMAT:
	return "Invalid timestamp. Provide it according to ISO 8601";
  case ServerErrorCode::NO_PEERS_PRESENTED   : return "No peers presented";
  case ServerErrorCode::INVALID_PRESHARED_KEY: return "Invalid preshared key";
  case ServerErrorCode::INVALID_PEER_STATUS  : return "Peer status is out range";
  case ServerErrorCode::INVALID_ADD_ALLOWEDIP:
	return "One or more elements of \"addAllowedIps\" are invalid";
  case ServerErrorCode::INVALID_REMOVE_ALLOWEDIP:
	return "One or more elements of \"removeAllowedIps\" are invalid";
  case ServerErrorCode::PARTICULAR_ALLOWED_IP_NOT_FOUND:
	return "{} not found";  // allowed ip will be inserted then

  case ServerErrorCode::INVALID_PRIVATE_KEY    : return "Invalid private key";
  case ServerErrorCode::INVALID_LISTEN_ADDRESS : return "Invalid listen address";
  case ServerErrorCode::INVALID_PUBLIC_ENDPOINT: return "Invalid public endpoint";
  case ServerErrorCode::INVALID_LISTEN_PORT:
	return "Invalid listen port. It must be in range [1; 65535]";
  case ServerErrorCode::NETWORK_CAPACITY_OUT_OF_RANGE:
	return "The tunnel network capacity is exhausted";
  case ServerErrorCode::ALLOWED_IP_NOT_FOUND   : return "Allowed ip not found";
  case ServerErrorCode::ALLOWED_IP_NOT_PROVIDED: return "No allowed ip is provided";

  case ServerErrorCode::KEY_MISSING: return "{} missing";  // key name will be inserted then
  case ServerErrorCode::VALUE_MUST_BE_STRING: return "One or more key values must be string";
  case ServerErrorCode::VALUE_MUST_BE_UNSIGNED_INTEGER:
	return "One or more key values must be unsigned integer";
  case ServerErrorCode::VALUE_MUST_BE_SIGNED_INTEGER:
	return "One or more key values must be signed integer";
  case ServerErrorCode::VALUE_MUST_BE_BOOL : return "One or more key values must be boolean";
  case ServerErrorCode::VALUE_MUST_BE_FLOAT: return "One or more key values must be float";
  case ServerErrorCode::VALUE_MUST_BE_ARRAY: return "One or more key values must be array";

  default                                  : return "";
  }
}

/**
 * Convert server error code to JSON key name.
 * @part code error code
 * @retval JSON key name string
 */
inline std::string serverErrorCodeToJsonKey(ServerErrorCode code) {
  switch (code) {
  case ServerErrorCode::METHOD_NOT_ALLOWED             : return "methodNotAllowed";
  case ServerErrorCode::INTERNAL_SERVER_ERROR          : return "internalServerError";
  case ServerErrorCode::BAD_REQUEST_URL                : return "badRequestUrl";

  case ServerErrorCode::PEER_NOT_FOUND                 : return "peerNotFound";
  case ServerErrorCode::PUBLIC_KEY_REQUIRED            : return "publicKeyRequired";
  case ServerErrorCode::PUBLIC_KEY_QUERY_REQUIRED      : return "publicKeyQueryRequired";
  case ServerErrorCode::INVALID_PUBLIC_KEY             : return "invalidPublicKey";
  case ServerErrorCode::OLD_PUBLIC_KEY_QUERY_REQUIRED  : return "oldPublicKeyQueryRequired";
  case ServerErrorCode::INVALID_OLD_PUBLIC_KEY         : return "invalidOldPublicKey";
  case ServerErrorCode::INVALID_PERSISTENT_KEEPALIVE   : return "invalidPersistentKeepalive";
  case ServerErrorCode::INVALID_ALLOWED_IP             : return "invalidAllowedIp";
  case ServerErrorCode::INVALID_EXPIRED_AT_FORMAT      : return "invalidExpiredAtFormat";
  case ServerErrorCode::NO_PEERS_PRESENTED             : return "noPeersPresented";
  case ServerErrorCode::INVALID_PRESHARED_KEY          : return "invalidPresharedKey";
  case ServerErrorCode::INVALID_PEER_STATUS            : return "invalidPeerStatus";
  case ServerErrorCode::INVALID_ADD_ALLOWEDIP          : return "invalidAddAllowedIp";
  case ServerErrorCode::INVALID_REMOVE_ALLOWEDIP       : return "invalidRemoveAllowedIp";
  case ServerErrorCode::PARTICULAR_ALLOWED_IP_NOT_FOUND: return "particularAllowedIpNotFound";

  case ServerErrorCode::INVALID_PRIVATE_KEY            : return "invalidPrivateKey";
  case ServerErrorCode::INVALID_LISTEN_ADDRESS         : return "invalidListenAddress";
  case ServerErrorCode::INVALID_PUBLIC_ENDPOINT        : return "invalidPublicEndpoint";
  case ServerErrorCode::INVALID_LISTEN_PORT            : return "invalidListenPort";
  case ServerErrorCode::NETWORK_CAPACITY_OUT_OF_RANGE  : return "networkCapacityOutOfRange";
  case ServerErrorCode::ALLOWED_IP_NOT_FOUND           : return "allowedIpNotFound";
  case ServerErrorCode::ALLOWED_IP_NOT_PROVIDED        : return "allowedIpNotProvided";

  case ServerErrorCode::KEY_MISSING                    : return "keyMissing";
  case ServerErrorCode::VALUE_MUST_BE_STRING           : return "valueMustBeString";
  case ServerErrorCode::VALUE_MUST_BE_UNSIGNED_INTEGER : return "valueMustBeUnsignedInteger";
  case ServerErrorCode::VALUE_MUST_BE_SIGNED_INTEGER   : return "valueMustBeSignedInteger";
  case ServerErrorCode::VALUE_MUST_BE_BOOL             : return "valueMustBeBool";
  case ServerErrorCode::VALUE_MUST_BE_FLOAT            : return "valueMustBeFloat";
  case ServerErrorCode::VALUE_MUST_BE_ARRAY            : return "valueMustBeArray";

  default                                              : return "";
  }
}

/**
 * Get smallest integer boundary value of ServerErrorCode.
 * @retval static_cast<ServerErrorCodeType>(ServerErrorCode::METHOD_NOT_ALLOWED)
 */
inline constexpr ServerErrorCodeType getServerErrorCodeMin() {
  return static_cast<ServerErrorCodeType>(ServerErrorCode::METHOD_NOT_ALLOWED);
}

/**
 * Get biggest integer boundary value of ServerErrorCode.
 * @retval static_cast<ServerErrorCodeType>(ServerErrorCode::VALUE_MUST_BE_ARRAY) */
inline constexpr ServerErrorCodeType getServerErrorCodeMax() {
  return static_cast<ServerErrorCodeType>(ServerErrorCode::VALUE_MUST_BE_ARRAY);
}

/**
 * Localizer interface
 */
class ILocalizer {
public:
  virtual ~ILocalizer() = default;

  /**
   * Transform code and Accept-Language header into human-readable error message.
   * @param code error code
   * @param accept_language_hdr HTTP Accept-Language header string
   * @param msg custom message. Method should manually process it <TT>msg.length() != 0</TT>
   * @retval Human-readable error message
   * @see RFC 3282 
   */
  virtual std::string getServerErrorMessage(ServerErrorCode code,
                                            std::string_view accept_language_hdr,
                                            std::string_view msg = "") const = 0;

protected:
  virtual bool validateLocaleName(std::string_view name) const = 0;
};

}  // namespace WgForge


#endif
