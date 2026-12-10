/*
 * wgforge.hpp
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

#ifndef WGFORGE_H
#define WGFORGE_H

#include <arpa/inet.h>
#include <libeconf.h>
#include <sqlite3.h>

#include <boost/describe.hpp>
#include <boost/json.hpp>
#include <wgallowedip.hpp>
#include <wginterface.hpp>
#include <wgprivatekey.hpp>

#include "json_utils.hpp"

// Some cli option should be ignores for Windows Family
#if defined(_WIN32) || defined(_WIN64)
  #define WGFORGE_CLI_WINDOWS
#endif

// As well as for MacOS
#ifdef __MACOS__
  #define WGFORGE_CLI_MACOS
#endif

#ifdef __linux__
  #define WGFORGE_CLI_LINUX
#endif

/**
 * @brief Thread safety type for libwgcpp. Default one is SingleThreaded.
 */
#ifndef WGFORGE_THREAD_SAFETY
  #define WGFORGE_THREAD_SAFETY SingleThreaded
#endif

#ifdef WGFORGE_CLI_WINDOWS
  #define ENDLINE "\r\n"
#else
  #define ENDLINE "\n"
#endif

// Ansi escape sequencies for pretty CLI formatting
#define WGFORGE_CORE_ORANGE_COLOR     "\033[38;5;208m"
#define WGFORGE_CORE_RED_COLOR        "\033[31m"
#define WGFORGE_CORE_GREEN_COLOR      "\033[32m"
#define WGFORGE_CORE_CLEAR_FORMATTING "\033[0m"

namespace WgForge {

// ConfigManager

#define WGFORGE_CONFIG_OK                   ECONF_SUCCESS  ///< Config operation succeded
#define WGFORGE_CONFIG_READONLY             -100           ///< Config opened in readonly mode
#define WGFORGE_CONFIG_CLOSED               -101           ///< Config is closed
#define WGFORGE_CONFIG_STRATEGY_NO_TARGET   -102           ///< Empty strategy (functor) provided
#define WGFORGE_CONFIG_NOMEM                -103  ///< Not enough memory to handle operation
#define WGFORGE_CONFIG_TRANSACTION_ACTIVE   -104  ///< Config is in transaction already
#define WGFORGE_CONFIG_TRANSACTION_INACTIVE -105  ///< Config isn't in transaction yet
#define WGFORGE_CONFIG_RUNTIME_ERROR        -106  ///< Runtime error occured

// ConfigWriteRegister

#define WGFORGE_CONFIG_WRITER_NOT_FOUND     -200  ///< Config writer not found

// ConfigReadRegister

#define WGFORGE_CONFIG_READER_NOT_FOUND     -300  ///< Config reader not found
#define WGFORGE_CONFIG_INVALID_TYPE         -301  ///< Invalid type provided for config reader

// Typedefs

using WgInterface = WgInterface<WGFORGE_THREAD_SAFETY>;
using WgPeer = WgPeer<WGFORGE_THREAD_SAFETY>;
using WgKey = WgKey<WGFORGE_THREAD_SAFETY>;
using WgPrivateKey = WgPrivateKey<WGFORGE_THREAD_SAFETY>;
using WgPublicKey = WgPublicKey<WGFORGE_THREAD_SAFETY>;
using WgPresharedKey = WgPresharedKey<WGFORGE_THREAD_SAFETY>;
using WgAllowedIP = WgAllowedIP<WGFORGE_THREAD_SAFETY>;
using WgEndpoint = WgEndpoint<WGFORGE_THREAD_SAFETY>;

template<typename T>
  requires boost::describe::has_describe_members<T>::value
void tag_invoke(boost::json::value_from_tag tag, boost::json::value& jv, const T& obj) {
  JsonUtils::tag_invoke<T, JsonUtils::snakeToCamel>(tag, jv, obj);
}

template<typename T>
  requires boost::describe::has_describe_members<T>::value
T tag_invoke(boost::json::value_to_tag<T> tag, const boost::json::value& jv) {
  return JsonUtils::tag_invoke<T, JsonUtils::snakeToCamel>(tag, jv);
}

}  // namespace WgForge

BOOST_DESCRIBE_ENUM(Protocol, IPv4, IPv6)

// Explicitly define WgPrivateKey (de-)serialization + validation
template<typename ThreadPolicy>
inline void tag_invoke(boost::json::value_from_tag, boost::json::value& jv,
                       const WgPrivateKey<ThreadPolicy>& key) {
  jv = key.toB64String();
}

template<typename ThreadPolicy>
inline WgPrivateKey<ThreadPolicy> tag_invoke(boost::json::value_to_tag<WgPrivateKey<ThreadPolicy>>,
                                             const boost::json::value& jv) {
  if (!jv.is_string())
	throw boost::system::system_error(boost::json::error::not_string,
	                                  "Private key must be a BASE64 string");

  const auto& b64_str = jv.as_string();
  try {
	return WgPrivateKey<ThreadPolicy>(b64_str.c_str());
  } catch (const std::exception& e) {
	throw boost::system::system_error(boost::json::error::syntax,
	                                  std::format("Invalid private key format: {}", e.what()));
  }
}

#endif  // WGFORGE_H
