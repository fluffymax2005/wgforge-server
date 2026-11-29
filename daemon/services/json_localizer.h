/*
 * json_localizer.h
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

#ifndef WGFORGE_JSON_LOCALIZER_H
#define WGFORGE_JSON_LOCALIZER_H

#include <filesystem>
#include <memory>
#include <unordered_map>

#include "defines.h"
#include "ilocalizer.hpp"
#include "ilogger.h"

namespace WgForge {

namespace fs = std::filesystem;

/**
 * Localizes interface via JSON files
 */
class JsonLocalizer : public ILocalizer {
public:
  /**
   * Construct localizer.
   * @param locales_dir path where .json locale file are placed
   * @param logger optional logger
   */
  explicit JsonLocalizer(const fs::path& locales_dir, std::shared_ptr<ILogger> logger);

  /**
   * Override of ILocalizer::getServerErrorMessage
   */
  virtual std::string getServerErrorMessage(ServerErrorCode code,
                                            std::string_view accept_language_hdr,
                                            std::string_view msg) const override;

private:
  /**
   * Return predefined JsonLocalizer::DEFAULT_LOCALE_ error message.
   * @param code error code
   * @retval human-readable predefined string
   */
  const std::string_view getHardcodedFallback(ServerErrorCode code) const noexcept;

  /**
   * Perform extracting locale from seperated file. Implaces values into JsonLocalizer::translations_.
   * @param locale_path full path to the file
   * @retval true extraction succeeded
   * @retval false otherwise
   */
  bool extractLocale(const fs::path& locale_path);

  /**
   * Implement custom processing for msg
   * @see for params see JsonLocalizer::getServerErrorMessage
   */
  std::string performCustomProcess(ServerErrorCode code, const std::string_view translated_str,
                                   std::string_view msg = "") const;

  // Storage: [locale][error_code] = "Error message"
  // Default: ["en_US"][ServerErrorCode::PEER_NOT_FOUND] = "Peer not found" (example)
  std::unordered_map<std::string, std::unordered_map<ServerErrorCode, std::string>> translations_;

  std::shared_ptr<ILogger> logger_;
  static constexpr auto DEFAULT_LOCALE_ = "en_US";

protected:
  virtual bool validateLocaleName(std::string_view name) const override;
};

}  // namespace WgForge


#endif
