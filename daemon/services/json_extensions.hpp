/*
 * json_extensions.hpp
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

#ifndef WGFORGE_JSON_EXTENSIONS_HPP
#define WGFORGE_JSON_EXTENSIONS_HPP

#include <boost/json.hpp>
#include <optional>

#include "defines.h"
#include "endpoint_invalid_argument.hpp"
#include "ilocalizer.hpp"

namespace WgForge {

class JsonExtensions {
public:
  template<typename T>
  static std::optional<T> get_optional_field(const json::object& j, std::string_view key,
                                             bool mandatory = true) {
	const auto* val = j.if_contains(key);
	if (val == nullptr) {
	  if (mandatory)
		throw EndpointInvalidArgument(ServerErrorCode::KEY_MISSING, key.data());
	  return std::nullopt;
	}

	if constexpr (std::is_same_v<T, std::string_view>) {
	  if (mandatory) {
		if (val->is_string())
		  return val->as_string();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_STRING, key.data());
	  }
	  if (val->is_string())
		return val->as_string();
	  return std::nullopt;
	} else if constexpr (std::is_same_v<T, std::uint64_t>) {
	  if (mandatory) {
		if (val->is_uint64())
		  return val->as_uint64();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_UNSIGNED_INTEGER, key.data());
	  }
	  if (val->is_uint64())
		return val->as_uint64();
	  return std::nullopt;
	} else if constexpr (std::is_same_v<T, std::int64_t>) {
	  if (mandatory) {
		if (val->is_int64())
		  return val->as_int64();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_SIGNED_INTEGER, key.data());
	  }
	  if (val->is_int64())
		return val->as_int64();
	  return std::nullopt;
	} else if constexpr (std::is_same_v<T, bool>) {
	  if (mandatory) {
		if (val->is_bool())
		  return val->as_bool();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_BOOL, key.data());
	  }
	  if (val->is_bool())
		return val->as_bool();
	  return std::nullopt;
	} else if constexpr (std::is_same_v<T, double>) {
	  if (mandatory) {
		if (val->is_double())
		  return val->as_double();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_FLOAT, key.data());
	  }
	  if (val->is_double())
		return val->as_double();
	  return std::nullopt;
	} else if constexpr (std::is_same_v<T, json::array>) {
	  if (mandatory) {
		if (val->is_array())
		  return val->as_array();
		throw EndpointInvalidArgument(ServerErrorCode::VALUE_MUST_BE_ARRAY, key.data());
	  }
	  if (val->is_array())
		return val->as_array();
	  return std::nullopt;
	} else {
	  static_assert(false, "Unsupported type");
	}
  }
};

}  // namespace WgForge

#endif  // WGFORGE_JSON_EXTENSIONS_HPP
