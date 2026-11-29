/*
 * endpoint_invalid_argument.hpp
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

#ifndef WGFORGE_ENDPOINT_INVALID_ARGUMENT_HPP
#define WGFORGE_ENDPOINT_INVALID_ARGUMENT_HPP

#include <stdexcept>
#include <string_view>

#include "ilocalizer.hpp"

namespace WgForge {

class EndpointInvalidArgument : public std::invalid_argument {
public:
  EndpointInvalidArgument(ServerErrorCode code, std::string msg = "")
      : std::invalid_argument(std::move(msg)), code_(code) {}

  ServerErrorCode code() const noexcept { return code_; }

private:
  ServerErrorCode code_;
};

}  // namespace WgForge

#endif  // WGFORGE_ENDPOINT_INVALID_ARGUMENT_HPP
