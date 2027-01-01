/*
 * Copyright (C) Internet Systems Consortium, Inc. ("ISC")
 *
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, you can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * See the COPYRIGHT file distributed with this work for additional
 * information regarding copyright ownership.
 */

#pragma once

/*
 * libnghttp2, which only DNS over HTTPS needs, opened by isc_nm_http_error()
 * (http.c).  Its functions are then called as ever, by these macros.
 */

#include <nghttp2/nghttp2.h>

#define ISC__NGHTTP2_SYMBOLS(_) \
	_(nghttp2_option_del) \
	_(nghttp2_option_new) \
	_(nghttp2_option_set_max_send_header_block_length) \
	_(nghttp2_select_next_protocol) \
	_(nghttp2_session_callbacks_del) \
	_(nghttp2_session_callbacks_new) \
	_(nghttp2_session_callbacks_set_on_begin_headers_callback) \
	_(nghttp2_session_callbacks_set_on_data_chunk_recv_callback) \
	_(nghttp2_session_callbacks_set_on_frame_recv_callback) \
	_(nghttp2_session_callbacks_set_on_header_callback) \
	_(nghttp2_session_callbacks_set_on_stream_close_callback) \
	_(nghttp2_session_client_new3) \
	_(nghttp2_session_del) \
	_(nghttp2_session_get_stream_user_data) \
	_(nghttp2_session_mem_recv) \
	_(nghttp2_session_mem_send) \
	_(nghttp2_session_server_new3) \
	_(nghttp2_session_set_stream_user_data) \
	_(nghttp2_session_terminate_session) \
	_(nghttp2_session_want_read) \
	_(nghttp2_session_want_write) \
	_(nghttp2_submit_request) \
	_(nghttp2_submit_response) \
	_(nghttp2_submit_rst_stream) \
	_(nghttp2_submit_settings)

#define _(symbol) extern __typeof__(symbol) *isc__##symbol;
ISC__NGHTTP2_SYMBOLS(_)
#undef _

#define nghttp2_option_del(...) \
	((*isc__nghttp2_option_del)(__VA_ARGS__))
#define nghttp2_option_new(...) \
	((*isc__nghttp2_option_new)(__VA_ARGS__))
#define nghttp2_option_set_max_send_header_block_length(...) \
	((*isc__nghttp2_option_set_max_send_header_block_length)(__VA_ARGS__))
#define nghttp2_select_next_protocol(...) \
	((*isc__nghttp2_select_next_protocol)(__VA_ARGS__))
#define nghttp2_session_callbacks_del(...) \
	((*isc__nghttp2_session_callbacks_del)(__VA_ARGS__))
#define nghttp2_session_callbacks_new(...) \
	((*isc__nghttp2_session_callbacks_new)(__VA_ARGS__))
#define nghttp2_session_callbacks_set_on_begin_headers_callback(...) \
	((*isc__nghttp2_session_callbacks_set_on_begin_headers_callback)(__VA_ARGS__))
#define nghttp2_session_callbacks_set_on_data_chunk_recv_callback(...) \
	((*isc__nghttp2_session_callbacks_set_on_data_chunk_recv_callback)(__VA_ARGS__))
#define nghttp2_session_callbacks_set_on_frame_recv_callback(...) \
	((*isc__nghttp2_session_callbacks_set_on_frame_recv_callback)(__VA_ARGS__))
#define nghttp2_session_callbacks_set_on_header_callback(...) \
	((*isc__nghttp2_session_callbacks_set_on_header_callback)(__VA_ARGS__))
#define nghttp2_session_callbacks_set_on_stream_close_callback(...) \
	((*isc__nghttp2_session_callbacks_set_on_stream_close_callback)(__VA_ARGS__))
#define nghttp2_session_client_new3(...) \
	((*isc__nghttp2_session_client_new3)(__VA_ARGS__))
#define nghttp2_session_del(...) \
	((*isc__nghttp2_session_del)(__VA_ARGS__))
#define nghttp2_session_get_stream_user_data(...) \
	((*isc__nghttp2_session_get_stream_user_data)(__VA_ARGS__))
#define nghttp2_session_mem_recv(...) \
	((*isc__nghttp2_session_mem_recv)(__VA_ARGS__))
#define nghttp2_session_mem_send(...) \
	((*isc__nghttp2_session_mem_send)(__VA_ARGS__))
#define nghttp2_session_server_new3(...) \
	((*isc__nghttp2_session_server_new3)(__VA_ARGS__))
#define nghttp2_session_set_stream_user_data(...) \
	((*isc__nghttp2_session_set_stream_user_data)(__VA_ARGS__))
#define nghttp2_session_terminate_session(...) \
	((*isc__nghttp2_session_terminate_session)(__VA_ARGS__))
#define nghttp2_session_want_read(...) \
	((*isc__nghttp2_session_want_read)(__VA_ARGS__))
#define nghttp2_session_want_write(...) \
	((*isc__nghttp2_session_want_write)(__VA_ARGS__))
#define nghttp2_submit_request(...) \
	((*isc__nghttp2_submit_request)(__VA_ARGS__))
#define nghttp2_submit_response(...) \
	((*isc__nghttp2_submit_response)(__VA_ARGS__))
#define nghttp2_submit_rst_stream(...) \
	((*isc__nghttp2_submit_rst_stream)(__VA_ARGS__))
#define nghttp2_submit_settings(...) \
	((*isc__nghttp2_submit_settings)(__VA_ARGS__))
