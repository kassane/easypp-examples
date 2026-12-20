#pragma once

#include <cstdint>
#include <vector>

namespace life {

/// A rectangular board with wraparound on both axes.
class Grid {
public:
    /// Create an empty board. Both dimensions must be positive.
    Grid(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    /// Test a cell. On a board of width 12, (-1, 0) and (11, 0) name the same cell.
    bool alive(int x, int y) const;
    /// Set a cell, wrapping coordinates as in alive().
    void set(int x, int y, bool alive);
    /// Flip a cell between alive and dead.
    void toggle(int x, int y);
    /// Make every cell dead without resizing the board.
    void clear();
    /// Count all live cells in the current generation.
    int population() const;

    bool operator==(const Grid& other) const = default;

private:
    int index(int x, int y) const;

    int width_;
    int height_;
    std::vector<std::uint8_t> cells_;
};

/**
 * @brief Compute one generation in parallel with OpenMP.
 *
 * A cell with three live neighbors becomes or stays alive. With two live
 * neighbors it keeps its state. All other cells die.
 *
 * @param[in] from Board at the start of the generation.
 * @param[out] to A separate board of the same size, overwritten row by row.
 * @return The new population, accumulated as the threads finish their rows.
 * @see step_serial()
 */
int step(const Grid& from, Grid& to);

/// Apply the same rule as step() on one thread and return the new population.
int step_serial(const Grid& from, Grid& to);

/// Return the OpenMP upper bound on the number of threads for step().
int threads();

}
