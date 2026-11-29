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
#include <stdexcept>
#include <string>
#include <time_utils.hpp>
#include <vector>

#include "defines.h"
#include "endpoint_invalid_argument.hpp"
#include "ilocalizer.hpp"
#include "json_extensions.hpp"
#include "wgforge.h"

namespace WgForge {

struct CreatePeerRequest {
  bool generate_preshared_key = true;
  uint16_t persistent_keepalive;
  std::vector<std::string> allowed_ips;
  std::optional<std::string> expired_at;

  CreatePeerRequest(const json::object& o) {
	auto gen_key_opt = JsonExtensions::get_optional_field<bool>(o, "generatePresharedKey", false);
	generate_preshared_key = gen_key_opt.value_or(true);

	auto keepalive = JsonExtensions::get_optional_field<int64_t>(o, "persistentKeepalive").value();
	if (keepalive <= 0 || keepalive > std::numeric_limits<uint16_t>::max())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PERSISTENT_KEEPALIVE);
	persistent_keepalive = keepalive;

	auto ips = JsonExtensions::get_optional_field<json::array>(o, "allowedIps").value();
	allowed_ips.reserve(ips.size());

	for (auto i = 0; i < ips.size(); i++) {
	  try {
		std::string ip = ips[i].as_string().c_str();
		if (!WgAllowedIP::validate(ip))
		  throw std::invalid_argument("");
		allowed_ips.emplace_back(std::move(ip));
	  } catch (const boost::system::system_error&) {
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ALLOWED_IP);
	  } catch (const std::invalid_argument&) {
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ALLOWED_IP);
	  }
	}

	auto expired_opt = JsonExtensions::get_optional_field<std::string_view>(o, "expiredAt", false);
	if (expired_opt) {
	  try {
		validateIso8601Strptime(expired_opt.value().data());
		expired_at = expired_at.value();
	  } catch (const std::invalid_argument& e) {
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_EXPIRED_AT_FORMAT);
	  } catch (const std::exception& e) {
		throw e;
	  }
	}
  }
};

}  // namespace WgForge

#endif  // WGFORGE_CREATE_PEER_REQUEST_HPP
