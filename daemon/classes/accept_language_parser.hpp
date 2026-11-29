/*
 * accept_language_parser.hpp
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

#ifndef WGFORGE_ACCEPT_LANGUAGE_PARSE_HPP
#define WGFORGE_ACCEPT_LANGUAGE_PARSE_HPP


#include <algorithm>
#include <boost/beast/http.hpp>
#include <cctype>
#include <charconv>
#include <string>
#include <string_view>
#include <vector>

namespace WgForge {

namespace http = boost::beast::http;

/**
 * Accept-Language HTTP header parser.
 */
class AcceptLanguageParser {
public:
  struct LanguagePreference {
	std::string locale;     ///< Normalizer locale e.g "ru_RU" or "en"
	float q_factor = 1.0f;  ///< Locale priority
  };

  /**
   * Parse Boost.Beast request.
   * @param req Body specified request
   * @retval array of normalized locales in descending order
   */
  template<typename Body>
  static std::vector<std::string> parse(const http::request<Body>& req) {
	auto it = req.find(http::field::accept_language);
	if (it == req.end()) {
	  return {};
	}
	return parseString(it->value());
  }

  /**
   * Directly parse Accept-Language string value.
   * @param header_value null-terminated header string
   * @retval same as AcceptLanguageParser::parse
   */
  static std::vector<std::string> parseString(std::string_view header_value) {
	if (header_value.empty()) {
	  return {};
	}

	std::vector<LanguagePreference> preferences;

	// Divide by ','
	size_t start = 0;
	while (start < header_value.size()) {
	  size_t end = header_value.find(',', start);
	  if (end == std::string_view::npos) {
		end = header_value.size();
	  }

	  std::string_view token = trim(header_value.substr(start, end - start));
	  start = end + 1;

	  if (token.empty())
		continue;

	  // Разбираем элементы вида "ru-RU;q=0.9"
	  auto pref = parseItem(token);
	  if (!pref.locale.empty() && pref.locale != "*") {
		preferences.push_back(std::move(pref));
	  }
	}

	// Стабильная сортировка по убыванию q-factor (при равенстве сохраняем порядок из заголовка)
	std::stable_sort(preferences.begin(), preferences.end(),
	                 [](const LanguagePreference& a, const LanguagePreference& b) {
	                   return a.q_factor > b.q_factor;
	                 });

	// Формируем итоговый список строк
	std::vector<std::string> result;
	result.reserve(preferences.size());
	for (auto& item : preferences) {
	  result.push_back(std::move(item.locale));
	}

	return result;
  }

private:
  /**
   * Removed unused symbols.
   * @param s string containing locale and priority
   * @retval trimmed token
   */
  static std::string_view trim(std::string_view s) noexcept {
	size_t first = s.find_first_not_of(" \t");
	if (first == std::string_view::npos)
	  return {};
	size_t last = s.find_last_not_of(" \t");
	return s.substr(first, (last - first + 1));
  }

  /*
   * Normalize locale to POSIX.
   * @param tag extracted from header raw locale (e.g. "ru-ru")
   * @retval normalized locale
   * @example "EN-us" -> "en_US", "ru-ru" -> "ru_RU"
   */
  static std::string normalizeLocale(std::string_view tag) {
	std::string res(tag);

	// 1. Replace '-' with '_'
	for (char& c : res) {
	  if (c == '-')
		c = '_';
	}

	// 2. Bring to the form of xx_XX. Only tag.length() == 5 is took into account
	if (res.size() == 5 && res[2] == '_') {
	  res[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(res[0])));
	  res[1] = static_cast<char>(std::tolower(static_cast<unsigned char>(res[1])));
	  res[3] = static_cast<char>(std::toupper(static_cast<unsigned char>(res[3])));
	  res[4] = static_cast<char>(std::toupper(static_cast<unsigned char>(res[4])));
	}

	return res;
  }

  /**
   * Parse item
   * @param item which includes locale and priority
   * @retval parsed item containing language preference and tag
   */
  static LanguagePreference parseItem(std::string_view item) {
	size_t semi_pos = item.find(';');
	std::string_view tag_part =
	    (semi_pos != std::string_view::npos) ? trim(item.substr(0, semi_pos)) : item;

	float q = 1.0f;

	if (semi_pos != std::string_view::npos) {
	  std::string_view param = trim(item.substr(semi_pos + 1));
	  // Searching for q=...
	  if (param.starts_with("q=") || param.starts_with("Q=")) {
		std::string_view q_val_str = trim(param.substr(2));

		float parsed_q = 1.0f;
		auto [ptr, ec] =
		    std::from_chars(q_val_str.data(), q_val_str.data() + q_val_str.size(), parsed_q);
		if (ec == std::errc{}) {
		  q = parsed_q;
		}
	  }
	}

	return {normalizeLocale(tag_part), q};
  }
};

}  // namespace WgForge


#endif
