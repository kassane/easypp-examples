#pragma once

// Networking with Boost.Asio. The header does not include Asio (the server
// hides it behind a pointer), which keeps compile times of users low.

#include "store/store.hpp"

#include <memory>
#include <string>
#include <vector>

namespace kv {

/// A TCP server with one Asio coroutine per connection.
///
/// The server borrows its store. Construct the store first so it outlives
/// all the worker threads.
class Server {
public:
    /// Start listening on all IPv4 interfaces with at least one worker.
    /// Pass zero for the port to let the operating system choose one.
    Server(Store& store, unsigned short port, int threads);
    /// Stop the server and join its workers.
    ~Server();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    /// Return the bound port, including a port selected automatically.
    unsigned short port() const;
    /// Return the number of worker threads.
    int threads() const;
    /// Wait for SIGINT or SIGTERM and then stop the server.
    void run_until_signal();
    /// Stop the event loop and join the workers from the calling thread.
    void stop();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

/// Exchange a sequence of requests over one TCP connection.
///
/// Supply one JSON object per string without a trailing newline. The client
/// waits for each reply before sending the next request and returns the
/// replies in order, without their line endings.
std::vector<std::string> request(const std::string& host, unsigned short port, const std::vector<std::string>& lines);

}
