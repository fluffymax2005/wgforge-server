/*
 * json_utils.hpp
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

#ifndef WGFORGE_JSON_UTILS_HPP
#define WGFORGE_JSON_UTILS_HPP

#include <boost/describe.hpp>
#include <boost/json.hpp>
#include <boost/mp11/algorithm.hpp>
#include <cctype>
#include <concepts>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>

namespace WgForge {
namespace JsonUtils {

namespace json = boost::json;
namespace describe = boost::describe;

/**
 * Remove all null keys from Boost.Json object
 * @param o object to process
 */
[[deprecated("Should not be manually used. For Boost.Json use parametrized tag_invoke")]]
inline void removeNulls(json::object& o) {
  for (auto it = o.begin(); it != o.end();) {
	if (it->value().is_null())
	  it = o.erase(it);
	else
	  ++it;
  }
}

/*
 * Convert snake_case field name into camelCase
 * @param s string to convert to
 * @retval converted string
 * @example "peer_id" -> "peerId"
 */
inline std::string snakeToCamel(std::string_view s) {
  std::string result;
  result.reserve(s.size());
  auto capitalizeNext = false;
  for (const auto c : s) {
	if (c == '_') {
	  capitalizeNext = true;
	} else {
	  result += capitalizeNext ? std::toupper(c) : c;
	  capitalizeNext = false;
	}
  }

  return result;
}

/*
 * General-purposed optional indicator
 */
template<typename T>
struct is_optional : std::false_type {};

template<typename T>
constexpr bool is_optional_v = is_optional<T>::value;

/*
 * Optional type is always "optional"
 */
template<typename T>
struct is_optional<std::optional<T>> : std::true_type {};

/**
 * Member traits
 */
template<typename T>
struct member_traits;

template<typename Class, typename Type>
struct member_traits<Type Class::*> {
  using class_type = Class;
  using member_type = Type;
};

/**
 * Type alias for JSON key strategy function
 */
using JsonKeyStrategyFn = std::string(*)(std::string_view);

/**
 * Concept for JSON key strategy
 */
template<auto Strategy = snakeToCamel>
concept JsonKeyStrategy = std::same_as<decltype(Strategy), JsonKeyStrategyFn>;

/**
 * Extract camelCase JSON key for structure field pointer
 * @retval string representation of field
 */
template<auto MemberPtr, auto Strategy = snakeToCamel>
  requires JsonKeyStrategy<Strategy>
inline const std::string& jsonKey() {
  static const std::string key = [] {
	using Class = typename member_traits<decltype(MemberPtr)>::class_type;
	using Members = describe::describe_members<Class, describe::mod_any_access>;

	std::string raw_name;

	boost::mp11::mp_for_each<Members>([&](auto D) {
	  if constexpr (std::is_same_v<std::remove_cv_t<decltype(D.pointer)>, std::remove_cv_t<decltype(MemberPtr)>>) {
		if (D.pointer == MemberPtr)
		  raw_name = D.name;
	  }
	});

	if (raw_name.empty())
	  throw std::logic_error("Field pointer was not registered in BOOST_DESCRIBE");

	return Strategy(raw_name);
  }();

  return key;
}

/**
 * Universal serialization into Boost.Json value (C++ struct -> JSON)
 */
template<typename T, auto Strategy = snakeToCamel>
  requires describe::has_describe_members<T>::value && JsonKeyStrategy<Strategy>
void tag_invoke(json::value_from_tag, json::value& jv, const T& obj) {
  auto& jobj = jv.emplace_object();

  // Iterate over all obj's structure described by BOOST_DESCRIBE
  boost::mp11::mp_for_each<describe::describe_members<T, describe::mod_public>>([&](auto D) {
	auto key = Strategy(D.name);
	const auto& val = obj.*D.pointer;

	// If field is std::optional and .empty() then does nothing
	if constexpr (is_optional_v<std::decay_t<decltype(val)>>) {
	  if (val.has_value())
		jobj[key] = json::value_from(*val);
	} else {
	  jobj[key] = json::value_from(val);
	}
  });
}

/**
 * Universal deserialization from Boost.Json value (JSON -> C++ struct)
 * @throw boost::system::system_error if either field validation failed according type or obligating field is missing. Throws if jv is not malformed JSON object
 */
template<typename T, auto Strategy = snakeToCamel>
  requires describe::has_describe_members<T>::value && JsonKeyStrategy<Strategy>
T tag_invoke(json::value_to_tag<T>, const json::value& jv) {
  const auto& jobj = jv.as_object();
  T obj{};

  boost::mp11::mp_for_each<describe::describe_members<T, describe::mod_public>>([&](auto D) {
	auto key = Strategy(D.name);
	using MemberType = std::decay_t<decltype(obj.*D.pointer)>;

	if (const auto* p = jobj.if_contains(key)) {
	  // Json contains requeted field. Serialize and validate
	  if constexpr (is_optional_v<MemberType>) {
		if (p->is_null())
		  obj.*D.pointer = std::nullopt;
		else
		  obj.*D.pointer = json::value_to<typename MemberType::value_type>(*p);
	  } else {
		obj.*D.pointer = json::value_to<MemberType>(*p);
	  }
	} else {
	  // Field is not in JSON
	  if constexpr (is_optional_v<MemberType>) {
		obj.*D.pointer = std::nullopt;  // for nullopt is OK. May not be presented
	  } else {
		// Mandatory field is missing
		throw boost::system::system_error(json::error::syntax,
		                                  std::format("Missing required field: {}", key));
	  }
	}
  });
  return obj;
}

/**
 * Case independent string comparing
 * @param a 1st string to compare
 * @param b 2st string to compare with
 * @retval <TT>a.size() == b.size()</TT> and all characters of a and b are case independently same
 */
inline constexpr bool iEquals(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size())
	return false;
  for (auto i = 0; i < a.size(); i++)
	if (std::tolower(a[i]) != std::tolower(b[i]))
	  return false;
  return true;
}

/**
 * Deserialize JSON value (string or integer) into enum value
 * @param jv JSON value to parse from
 * @retval std::nullopt if conversion failed
 * @retval converted value
 */
template<typename Enum>
  requires std::is_enum_v<Enum>
inline std::optional<Enum> deserializeEnum(const json::value& jv, bool* invalid_type = nullptr) {
  using Enumerators = describe::describe_enumerators<Enum>;
  std::optional<Enum> result;

  // 1. Value is integer
  if (jv.is_int64()) {
	auto val = jv.as_int64();
	boost::mp11::mp_for_each<Enumerators>([&](auto D) {
	  if (static_cast<int64_t>(D.value) == val)
		result = D.value;
	});
	if (result && invalid_type)
	  *invalid_type = false;
  } else if (jv.is_string()) {  // 2. Value is string
	const auto& str = jv.as_string();
	boost::mp11::mp_for_each<Enumerators>([&](auto D) {
	  if (iEquals(str, D.name))
		result = D.value;
	});
	if (result && invalid_type)
	  *invalid_type = false;
  } else {
	if (invalid_type)
	  *invalid_type = true;
  }

  return result;
}

/**
 * Serialize enum value
 * @param val value to serialize
 * @retval converted value
 */
template<typename Enum>
  requires std::is_enum_v<Enum>
inline constexpr std::string_view serializeEnum(Enum val) {
  using Enumerators = describe::describe_enumerators<Enum>;
  std::string_view result = "Unknown";

  boost::mp11::mp_for_each<Enumerators>([&](auto D) {
	if (D.value == val)
	  result = D.name;
  });

  return result;
}


}  // namespace JsonUtils
}  // namespace WgForge

#endif  // WGFORGE_JSON_UTILS_HPP
