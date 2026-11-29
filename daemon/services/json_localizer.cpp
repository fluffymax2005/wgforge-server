/*
 * json_localizer.cpp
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

#include "json_localizer.h"

#include <fstream>
#include <system_error>

#include "accept_language_parser.hpp"
#include "defines.h"

namespace WgForge {

JsonLocalizer::JsonLocalizer(const fs::path& locales_dir, std::shared_ptr<ILogger> logger) {
  if (logger)
	logger_ = std::move(logger);

  // Fill default hardlinked localization. May be changed later
  for (auto i = getServerErrorCodeMin(); i <= getServerErrorCodeMax(); i++) {
	const auto CODE = static_cast<ServerErrorCode>(i);
	translations_[DEFAULT_LOCALE_][CODE] = serverErrorCodeToString(CODE);
  }

  std::error_code ec;
  try {
	if (!fs::exists(locales_dir, ec))
	  throw std::runtime_error("");

	for (const auto& entry : fs::directory_iterator(locales_dir)) {
	  if (entry.path().extension() != ".json" || !validateLocaleName(entry.path().stem().string()))
		continue;
	  logger_->info(std::format("Extracting locale by path \"{}\"", entry.path().string()));

	  if (!extractLocale(entry.path()) && logger_)
		logger_->warn(
		    std::format("Failed to extract \"{}\" locale by path \"{}\". Check out logs above",
			            entry.path().stem().string(), entry.path().string()));
	}
  } catch (const std::runtime_error&) {
	if (logger_)
	  logger_->warn(
	      std::format("Locales directory \"{}\" does not exist. Running default locale \"{}\"",
		              locales_dir.string(), DEFAULT_LOCALE_));
  } catch (const std::exception& e) {
	if (logger_)
	  logger_->warn(std::format(
	      "Caught unhandled exception while initializing localizer. Message: {}", e.what()));
  }
}

bool JsonLocalizer::validateLocaleName(std::string_view name) const {
  if (name.size() != 5 || name[2] != '_')
	return false;
  return std::islower(name[0]) && std::islower(name[1]) && std::isupper(name[3]) &&
         std::isupper(name[4]);
}

std::string JsonLocalizer::getServerErrorMessage(ServerErrorCode code,
                                                 std::string_view accept_language_hdr,
                                                 std::string_view msg) const {
  const auto PREFERRED_LOCALES = AcceptLanguageParser::parseString(accept_language_hdr);

  // Searching for requested locale
  for (const auto& locale : PREFERRED_LOCALES) {
	if (auto loc_it = translations_.find(locale); loc_it != translations_.end()) {
	  if (auto msg_it = loc_it->second.find(code); msg_it != loc_it->second.end()) {
		return performCustomProcess(code, msg_it->second, msg);
	  }
	}
  }

  // Nothing found then return default locale
  return performCustomProcess(code, getHardcodedFallback(code), msg);
}

std::string JsonLocalizer::performCustomProcess(ServerErrorCode code,
                                                const std::string_view translated_str,
                                                std::string_view msg) const {
  if (code == ServerErrorCode::PARTICULAR_ALLOWED_IP_NOT_FOUND ||
      code == ServerErrorCode::KEY_MISSING) {
	// Insert not found allowed ip or key name
	if (msg.empty())
	  return std::string(getHardcodedFallback(code));

	auto pos = translated_str.find("{}");
	if (pos == std::string_view::npos)
	  return std::string(getHardcodedFallback(code));

	std::string res;
	res.reserve(translated_str.length() + msg.length());
	res.append(translated_str.substr(0, pos));
	res.append("\"");
	res.append(msg);
	res.append("\"");
	res.append(translated_str.substr(pos + 2));

	return res;
  }


  return std::string(translated_str);
}

const std::string_view JsonLocalizer::getHardcodedFallback(ServerErrorCode code) const noexcept {
  return translations_.at(DEFAULT_LOCALE_).at(code);
}

bool JsonLocalizer::extractLocale(const fs::path& locale_path) {
  std::ifstream tu;  // translation unit
  tu.open(locale_path, std::ios::in | std::ios::binary);
  if (!tu.is_open()) {
	logger_->warn(
	    std::format("Failed to open translation unit by path \"{}\"", locale_path.string()));
	return false;
  }

  // Get file size
  tu.seekg(0, std::ios::end);
  auto file_size = tu.tellg();
  if (file_size < 0) {
	logger_->warn(std::format("\"{}\" is empty", locale_path.string()));
	return false;
  }
  tu.seekg(0, std::ios::beg);

  // Read file containment into string
  std::string content(file_size, '\0');
  if (!tu.read(content.data(), file_size)) {
	logger_->warn(std::format("Failed to read \"{}\" containment", locale_path.string()));
	return false;
  }
  tu.close();

  // Parse json
  boost::system::error_code ec;
  auto jv = json::parse(content.c_str(), ec);
  if (ec || !jv.is_object()) {
	logger_->warn(std::format("\"{}\" is not valid JSON file", locale_path.string()));
	return false;
  }

  // Parse json
  const auto& o = jv.as_object();
  std::unordered_map<ServerErrorCode, std::string>
      map;  // temporal map for json. Will be moved later
  for (auto i = getServerErrorCodeMin(); i <= getServerErrorCodeMax(); i++) {
	const auto KEY = serverErrorCodeToJsonKey(static_cast<ServerErrorCode>(i));
	if (!o.contains(KEY)) {
	  logger_->warn(
	      std::format("\"{}\" does not contain mandatory key \"{}\". Skip processing file",
		              locale_path.string(), KEY));
	  return false;
	}
	const auto& jkey = o.at(KEY);
	if (!jkey.is_string()) {
	  logger_->warn(std::format("\"{}\" value is not string for file \"{}\". Skip processing file",
	                            KEY, locale_path.string()));
	  return false;
	}
	map[static_cast<ServerErrorCode>(i)] = jkey.as_string();
  }

  // Parsing succeeded. Emplacing locale
  translations_[locale_path.stem().string()] = std::move(map);

  return true;
}



}  // namespace WgForge
