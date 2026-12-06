/*
 * create_peer_request.hpp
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

#ifndef WGFORGE_CREATE_PEER_REQUEST_HPP
#define WGFORGE_CREATE_PEER_REQUEST_HPP

#include <boost/json.hpp>
#include <cstdint>
#include <json_utils.hpp>
#include <stdexcept>
#include <string>
#include <time_utils.hpp>
#include <vector>
#include <wgforge.hpp>

#include "defines.h"
#include "endpoint_invalid_argument.hpp"
#include "ilocalizer.hpp"

namespace WgForge {

struct CreatePeerRequest {
  bool generate_preshared_key = true;
  uint16_t persistent_keepalive = 25;
  std::vector<std::string> allowed_ips;
  std::optional<std::string> expired_at;
};

BOOST_DESCRIBE_STRUCT(CreatePeerRequest, (),
                      (generate_preshared_key, persistent_keepalive, allowed_ips, expired_at))

inline CreatePeerRequest tag_invoke(boost::json::value_to_tag<CreatePeerRequest>,
                                    const boost::json::value& jv) {
  if (!jv.is_object())
	throw EndpointInvalidArgument(ServerErrorCode::INVALID_JSON_PAYLOAD);

  const auto& jobj = jv.as_object();
  CreatePeerRequest req;
  std::string_view field_name;  // temporal string field representation. Fix boiler plate code

  if (const auto* p = jobj.if_contains(
          (field_name = JsonUtils::jsonKey<&CreatePeerRequest::generate_preshared_key>()))) {
	if (!p->is_bool())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());
	req.generate_preshared_key = p->as_bool();
  }

  if (const auto* p = jobj.if_contains(
          (field_name = JsonUtils::jsonKey<&CreatePeerRequest::persistent_keepalive>()))) {
	if (!p->is_int64())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());
	auto keepalive = p->as_int64();
	if (keepalive <= 0 || keepalive > std::numeric_limits<uint16_t>::max())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PERSISTENT_KEEPALIVE);
	req.persistent_keepalive = keepalive;
  }

  if (const auto* p =
          jobj.if_contains((field_name = JsonUtils::jsonKey<&CreatePeerRequest::allowed_ips>()))) {
	if (!p->is_array())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());


	const auto& arr = p->as_array();
	req.allowed_ips.reserve(arr.size());

	for (const auto& item : arr) {
	  if (!item.is_string())
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	  std::string ip = item.as_string().c_str();
	  if (!WgAllowedIP::validate(ip))
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ALLOWED_IP);

	  req.allowed_ips.emplace_back(std::move(ip));
	}
  } else {
	throw EndpointInvalidArgument(ServerErrorCode::ALLOWED_IP_NOT_PROVIDED);
  }

  if (const auto* p =
          jobj.if_contains((field_name = JsonUtils::jsonKey<&CreatePeerRequest::expired_at>()))) {
	if (!p->is_null()) {
	  if (!p->is_string())
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_EXPIRED_AT_FORMAT);

	  const auto& time = p->as_string();
	  try {
		validateIso8601Strptime(time.c_str());
		req.expired_at = std::string(time);
	  } catch (const std::invalid_argument& e) {
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_EXPIRED_AT_FORMAT);
	  }
	}
  }

  return req;
}

}  // namespace WgForge

#endif  // WGFORGE_CREATE_PEER_REQUEST_HPP
