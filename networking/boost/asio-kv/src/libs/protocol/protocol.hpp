#pragma once

// The wire protocol: one JSON object per line, in both directions.
//
//   {"op":"set","key":"k","value":<any JSON>}  ->  {"ok":true}
//   {"op":"get","key":"k"}                     ->  {"ok":true,"value":...} or {"ok":false,"error":"..."}
//   {"op":"del","key":"k"}                     ->  {"ok":true,"deleted":true|false}
//   {"op":"keys"}                              ->  {"ok":true,"keys":[...]}
//   {"op":"size"}                              ->  {"ok":true,"size":N}
//
// Boost.JSON is only used in protocol.cpp, but easypp links it into everything
// that uses this library.

#include "store/store.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace kv {

/// Apply one JSON request to the store and return a reply without a line ending.
///
/// Malformed requests and missing keys on lookup return an error object with
/// `ok` set to false. Values written directly to the store must be valid JSON.
std::string handle(Store& store, std::string_view request);

/// Build a set request, treating the value as JSON when possible.
///
/// If parsing fails, the original text becomes a JSON string.
std::string make_set(const std::string& key, const std::string& value);

/// Request a stored JSON value by key.
std::string make_get(const std::string& key);

/// Request deletion. The reply reports whether the key existed.
std::string make_del(const std::string& key);

/// Request the keys in sorted order.
std::string make_keys();

/// Request the current number of keys.
std::string make_size();

/// Encode a command and its arguments, returning an empty string for an
/// unknown command or the wrong number of arguments.
std::string make_request(const std::vector<std::string>& words);

}
