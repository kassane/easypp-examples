#pragma once

#include "life/life.hpp"

#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>

namespace life {

/// Run a board on a worker thread, initially paused.
///
/// The worker computes each generation outside the lock. If the user edits
/// the board during a step, the worker discards the result and starts again
/// from the edited board. The window can read a snapshot in the meantime.
class Simulation {
public:
    Simulation(int width, int height);
    ~Simulation(); // stops and joins the worker thread

    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void set_running(bool running);
    bool running() const;
    /// Queue one generation. Check generation() to see when the worker finishes.
    void step_once();
    void set_speed(double generations_per_second);

    /// Copy the most recent board into `out`.
    void read(Grid& out) const;
    /// Modify the board under the lock. Keep the callback short and avoid
    /// calling other methods of this simulation from inside it.
    void edit(const std::function<void(Grid&)>& change);

    std::uint64_t generation() const;
    /// Return the measured generations per second, updated about twice per second.
    double measured_rate() const;

private:
    void loop();

    // Shared state, guarded by mutex_. Generations are computed outside the
    // lock, so readers only ever wait for a copy, never for a whole step.
    mutable std::mutex mutex_;
    std::condition_variable wake_;
    Grid current_;
    std::uint64_t edits_ = 0;
    std::uint64_t generation_ = 0;
    int pending_steps_ = 0;
    double speed_ = 30.0;
    double measured_rate_ = 0.0;
    bool running_ = false;
    bool changed_ = false;
    bool quit_ = false;

    // Only touched by the worker thread.
    Grid work_;
    Grid next_;

    std::thread worker_; // last, so it starts after everything above exists
};

}
