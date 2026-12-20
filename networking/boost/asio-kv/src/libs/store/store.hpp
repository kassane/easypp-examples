#pragma once

#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace kv {

/// A thread-safe map from keys to serialized values.
///
/// Each operation locks the map independently. The store treats values
/// as plain text and leaves JSON validation to the protocol layer.
class Store {
public:
    /// Insert or replace a value.
    void set(const std::string& key, std::string value);
    /// Copy the value or return `std::nullopt` for a missing key.
    std::optional<std::string> get(const std::string& key) const;
    /// Return true only when the key was present and removed.
    bool erase(const std::string& key);
    /// Copy the keys in lexicographic order.
    std::vector<std::string> keys() const;
    /// Count the keys currently in the store.
    std::size_t size() const;

private:
    mutable std::mutex mutex_;
    std::map<std::string, std::string> values_;
};

}
