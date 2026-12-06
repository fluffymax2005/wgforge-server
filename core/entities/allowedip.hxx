/*
 * allowedip.hxx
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

#ifndef WGFORGE_ALLOWEDIP_HXX
#define WGFORGE_ALLOWEDIP_HXX

#include <optional>
#include <string>

#ifndef ODB_COMPILER
  #include <boost/describe.hpp>

  #include "json_utils.hpp"
#endif

namespace WgForge {

/**
 * @brief AllowedIPs record database table represention.
 */
#pragma db object table("AllowedIPs")

struct AllowedIP {
#pragma db id auto column("Id")
  int64_t id;

#pragma db column("Peer_id") not_null options("REFERENCES Peers(Id) ON DELETE CASCADE")
  int64_t peer_id;

#pragma db column("CIDR") type("TEXT")
  std::string cidr;

#pragma db column("Created_at") type("DATETIME") default("CURRENT_TIMESTAMP")
  std::string created_at;

#pragma db column("Updated_at") type("DATETIME")
  std::optional<std::string> updated_at;

#pragma db column("Deleted_at") type("DATETIME")
  std::optional<std::string> deleted_at;
};

#ifndef ODB_COMPILER

BOOST_DESCRIBE_STRUCT(AllowedIP, (), (id, peer_id, cidr, created_at, updated_at, deleted_at))

#endif

}  // namespace WgForge

#endif  // WGFORGE_ALLOWEDIP_HXX
