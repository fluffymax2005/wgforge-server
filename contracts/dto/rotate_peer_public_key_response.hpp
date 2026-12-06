/*
 * rotate_peer_public_key_response.hpp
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

#ifndef WGFORGE_ROTATE_PEER_PUBLIC_KEY_RESPONSE_HPP
#define WGFORGE_ROTATE_PEER_PUBLIC_KEY_RESPONSE_HPP

#include <boost/describe.hpp>
#include <string>

namespace WgForge {

struct RotatePeerPublicKeyResponse {
  std::string private_key;
  std::string public_key;
};

BOOST_DESCRIBE_STRUCT(RotatePeerPublicKeyResponse, (), (private_key, public_key))

}  // namespace WgForge

#endif  // WGFORGE_ROTATE_PEER_PUBLIC_KEY_RESPONSE_HPP
