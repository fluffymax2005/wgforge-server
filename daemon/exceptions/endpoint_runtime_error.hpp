/*
 * endpoint_runtime_error.hpp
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

#ifndef WGFORGE_ENDPOINT_RUNTIME_ERROR_HPP
#define WGFORGE_ENDPOINT_RUNTIME_ERROR_HPP

#include <stdexcept>

#include "ilocalizer.hpp"

namespace WgForge {

class EndpointRuntimeError : public std::runtime_error {
public:
  EndpointRuntimeError(std::string endpoint, std::string method, ServerErrorCode code,
                       std::string msg = "")
      : std::runtime_error(std::move(msg))
      , endpoint_uri_(std::move(endpoint))
      , method_(std::move(method))
      , code_(std::move(code)) {}

  const std::string& uri() const noexcept { return endpoint_uri_; }

  const std::string& method() const noexcept { return method_; }

  ServerErrorCode code() const noexcept { return code_; }

private:
  std::string endpoint_uri_;
  std::string method_;
  ServerErrorCode code_;
};

}  // namespace WgForge

#endif  // WGFORGE_ENDPOINT_RUNTIME_ERROR_HPP
