/*
 * interface_config.hpp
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

#ifndef WGFORGE_INTERFACE_CONFIG_HPP
#define WGFORGE_INTERFACE_CONFIG_HPP

#include <net/if.h>

#include <boost/describe.hpp>
#include <cstring>
#include <exception>
#include <optional>
#include <wgallowedip.hpp>

#include "json_utils.hpp"
#include "wgforge.hpp"

namespace json = boost::json;

namespace WgForge {

/**
 * @brief Wireguard iface configuration
 */
struct InterfaceConfig {
  std::optional<std::string>
      iface;  ///< Interface name to read config for from /etc/wgforge/{}.conf
  std::optional<std::string> endpoint;  ///< Override interface config reading and send HTTP request

  std::string addr;          ///< IP address
  WgPrivateKey private_key;  ///< Private key
  std::string name;          ///< Name
  in_port_t listen_port;     ///< Listen port
  Protocol proto_type;       ///< Protocol type listening on. Reserved for future
  bool checkSubnet;          ///< Whether daemon check subnet occupation on startup
};




BOOST_DESCRIBE_STRUCT(InterfaceConfig, (),
                      (iface, endpoint, addr, private_key, name, listen_port, proto_type,
                       checkSubnet))


}  // namespace WgForge


#endif  // WGFORGE_INTERFACE_CONFIG_HPP
