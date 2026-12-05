/*
 * json_utils.hpp
 * wgforge-core — Core library for wgforge-server (C) and wgforge-cli (C)
 * Copyright (C) 2026  Ledovskiy Maksim aka fluffymax2005
 * <santech_montage@mail.ru>
 *
 * This file is part of wgforge.
 *
 * wgforge-core is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * wgforge-core is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with wgforge-core. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef WGFORGE_JSON_UTILS_HPP
#define WGFORGE_JSON_UTILS_HPP

#include <boost/json.hpp>

namespace WgForge {
namespace JsonUtils {

namespace json = boost::json;

inline void removeNulls(json::object& o) {
  for (auto it = o.begin(); it != o.end();) {
	if (it->value().is_null())
	  it = o.erase(it);
	else
	  ++it;
  }
}


}  // namespace JsonUtils


}  // namespace WgForge

#endif  // WGFORGE_JSON_UTILS_HPP
