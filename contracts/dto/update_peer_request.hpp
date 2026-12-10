/*
 * update_peer_request.hpp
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

#ifndef __WGFORGE_UPDATE_PEER_REQUEST_HPP__
#define __WGFORGE_UPDATE_PEER_REQUEST_HPP__

#include <boost/describe.hpp>
#include <cstdint>
#include <optional>
#include <peer.hxx>
#include <string>
#include <vector>

namespace WgForge {

struct UpdatePeerPayload {
  std::string public_key;
  std::optional<std::string> preshared_key;
  std::optional<Peer::Status> status;
  std::optional<std::string> description;
  std::optional<uint16_t> persistent_keepalive;
  std::optional<std::vector<std::string>> add_allowed_ips;
  std::optional<std::vector<std::string>> remove_allowed_ips;
  std::optional<std::string> expires_at;

  [[nodiscard("Peer update necessity should not be ignored")]]
  virtual bool requiresQuery() const noexcept {
	return preshared_key || status || description || persistent_keepalive || add_allowed_ips ||
	       remove_allowed_ips || expires_at;
  }
};

BOOST_DESCRIBE_STRUCT(UpdatePeerPayload, (),
                      (public_key, preshared_key, status, description, persistent_keepalive,
                       add_allowed_ips, remove_allowed_ips, expires_at))

struct UpdatePeerRequest : UpdatePeerPayload {
  std::optional<std::string> endpoint;
  std::optional<std::string> iface;

  UpdatePeerRequest() = default;

  [[nodiscard("Peer update necessity should not be ignored")]]
  bool requiresQuery() const noexcept override {
	return endpoint || iface || preshared_key || status || description || persistent_keepalive ||
	       add_allowed_ips || remove_allowed_ips || expires_at;
  }
};

}  // namespace WgForge


#endif  // __WGFORGE_UPDATE_PEER_REQUEST_HPP__
