/*
 * create_peer_response.hpp
 * wgforge-contracts — contracts for wgforge-server (C) and wgforge-cli  (C)
 * Copyright (C) 2026  Ledovskiy Maksim aka fluffymax2005
 * <santech_montage@mail.ru>
 *
 * This file is part of wgforge.
 *
 * wgforge-contracts is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * wgforge-contracts is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with wgforge-server. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef WGFORGE_CREATE_PEER_RESPONSE_HPP
#define WGFORGE_CREATE_PEER_RESPONSE_HPP

#include <boost/describe.hpp>
#include <string>

namespace WgForge {

struct CreatePeerResponse {
  std::string public_key;
  std::string private_key;
  std::string preshared_key;
  std::string tunnel_address;
};

BOOST_DESCRIBE_STRUCT(CreatePeerResponse, (),
                      (public_key, private_key, preshared_key, tunnel_address))

}  // namespace WgForge


#endif  // WGFORGE_CREATE_PEER_RESPONSE_HPP
