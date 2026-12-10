/*
 * update_peer_request_impl.hpp
 * wgforge-server — backend to manage wireguard
 * copyright (c) 2026  ledovskiy maksim aka fluffymax2005
 * <santech_montage@mail.ru>
 *
 * this file is part of wgforge.
 *
 * wgforge-server is free software: you can redistribute it and/or
 * modify it under the terms of the gnu lesser general public
 * license as published by the free software foundation,
 * either version 3 of the license, or (at your option) any later version.
 *
 * wgforge-server is distributed in the hope that it will be useful,
 * but without any warranty; without even the implied warranty of
 * merchantability or fitness for a particular purpose. see the gnu
 * lesser general public license for more details.
 *
 * you should have received a copy of the gnu lesser general public
 * license along with wgforge-server. if not, see <https://www.gnu.org/licenses/>.
 */

#ifndef WGFORGE_UPDATE_PEER_REQUEST_IMPL_HPP
#define WGFORGE_UPDATE_PEER_REQUEST_IMPL_HPP

#include <json_utils.hpp>
#include <update_peer_request.hpp>
#include <wgforge.hpp>

#include "endpoint_invalid_argument.hpp"
#include "ilocalizer.hpp"

namespace WgForge {

inline UpdatePeerPayload tag_invoke(json::value_to_tag<UpdatePeerPayload>,
                                    const boost::json::value& jv) {
  if (!jv.is_object())
	throw EndpointInvalidArgument(ServerErrorCode::INVALID_JSON_PAYLOAD);

  const auto& jobj = jv.as_object();
  UpdatePeerPayload payload;
  std::string_view field_name;

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::public_key>())) {
	if (!p->is_string())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& str = p->as_string();
	if (!WgPublicKey::validateB64StringKey(str))
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PUBLIC_KEY);
	payload.public_key = str;
  }

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::preshared_key>())) {
	if (!p->is_string())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& str = p->as_string();
	if (!WgPresharedKey::validateB64StringKey(str))
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PRESHARED_KEY);
	payload.preshared_key = str;
  }

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::status>())) {
	bool invalid_type;
	auto status_opt = JsonUtils::deserializeEnum<Peer::Status>(*p, &invalid_type);

	if (invalid_type)
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());
	if (!status_opt.has_value())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PEER_STATUS);
	payload.status = static_cast<Peer::Status>(p->as_int64());
  }

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::description>())) {
	if (!p->is_string())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& str = p->as_string();
	payload.description = str;
  }

  if (const auto* p = jobj.if_contains(
          field_name = JsonUtils::jsonKey<&UpdatePeerPayload::persistent_keepalive>())) {
	if (!p->is_int64())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& i = p->as_int64();
	if (i <= 0 || i > std::numeric_limits<uint16_t>::max())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_PERSISTENT_KEEPALIVE);
	payload.persistent_keepalive = i;
  }

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::add_allowed_ips>())) {
	if (!p->is_array())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& arr = p->as_array();
	payload.add_allowed_ips.emplace();
	payload.add_allowed_ips->reserve(arr.size());
	for (const auto& ip_val : arr) {
	  if (!ip_val.is_string())
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());
	  const auto& ip = ip_val.as_string();
	  if (!WgAllowedIP::validate(ip.c_str()))
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ADD_ALLOWEDIP);
	  payload.add_allowed_ips->push_back(ip.c_str());
	}
  }

  if (const auto* p =
          jobj.if_contains(field_name = JsonUtils::jsonKey<&UpdatePeerPayload::remove_allowed_ips>())) {
	if (!p->is_array())
	  throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());

	const auto& arr = p->as_array();
	payload.remove_allowed_ips.emplace();
	payload.remove_allowed_ips->reserve(arr.size());
	for (const auto& ip_val : arr) {
	  if (!ip_val.is_string())
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_ARGUMENT_TYPE, field_name.data());
	  const auto& ip = ip_val.as_string();
	  if (!WgAllowedIP::validate(ip.c_str()))
		throw EndpointInvalidArgument(ServerErrorCode::INVALID_REMOVE_ALLOWEDIP);
	  payload.remove_allowed_ips->push_back(ip.c_str());
	}
  }

  return payload;
}
}  // namespace WgForge

#endif  // WGFORGE_UPDATE_PEER_REQUEST_IMPL_HPP
