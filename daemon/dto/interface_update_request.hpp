/*
 * interface_update_request.hpp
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

#ifndef WGFORGE_INTERFACE_UPDATE_REQUEST_HPP
#define WGFORGE_INTERFACE_UPDATE_REQUEST_HPP

#include <netinet/in.h>

#include <boost/json.hpp>
#include <json_utils.hpp>
#include <limits>
#include <optional>
#include <string>
#include <wgforge.hpp>

#include "defines.h"
#include "endpoint_invalid_argument.hpp"
#include "ilocalizer.hpp"

namespace WgForge {

struct InterfaceUpdateRequest {
  std::optional<std::string> private_key;
  std::optional<std::string> address;
  std::optional<in_port_t> listen_port;
};

BOOST_DESCRIBE_STRUCT(InterfaceUpdateRequest, (), (private_key, address, listen_port))

inline InterfaceUpdateRequest tag_invoke(json::value_to_tag<InterfaceUpdateRequest>,
                                         const json::value& jv) {
  if (!jv.is_object())
	throw EndpointInvalidArgument(ServerErrorCode::INVALID_JSON_PAYLOAD);

  const auto& jobj = jv.as_object();
  InterfaceUpdateRequest req;
  std::string_view field_name;

  if (const auto* p = jobj.if_contains(
          (field_name = JsonUtils::jsonKey<&InterfaceUpdateRequest::private_key>()))) {
	if (!p->is_string())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& str = p->as_string();
	if (!WgPrivateKey::validateB64StringKey(str.c_str()))
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PRIVATE_KEY);
	req.private_key = str;
  }

  if (const auto* p =
          jobj.if_contains((field_name = JsonUtils::jsonKey<&InterfaceUpdateRequest::address>()))) {
	if (!p->is_string())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& str = p->as_string();
	if (!WgAllowedIP::validate(str.c_str()))
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_LISTEN_ADDRESS);
	req.address = str;
  }

  if (const auto* p = jobj.if_contains(
          (field_name = JsonUtils::jsonKey<&InterfaceUpdateRequest::listen_port>()))) {
	if (!p->is_int64())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& i = p->as_int64();
	if (i < 0 || i > std::numeric_limits<in_port_t>::max())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_LISTEN_ADDRESS);
	req.listen_port = i;
  }

  return req;
}

}  // namespace WgForge

#endif  // WGFORGE_INTERFACE_UPDATE_REQUEST_HPP
