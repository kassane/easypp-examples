#pragma once

#include "life/life.hpp"

#include <cstdint>
#include <string_view>

namespace life {

enum class Pattern { Glider, Spaceship, RPentomino, Pulsar, GliderGun };

/// Rows of '#' (alive) and '.' (dead).
std::string_view picture(Pattern pattern);

/// Overlay the live cells of `pattern` at (x, y), wrapping at the edges.
/// Dead cells in the pattern leave the board unchanged.
void place(Grid& grid, Pattern pattern, int x, int y);

/// Replace the board using `seed` and a probability `density` between zero and one.
void randomize(Grid& grid, double density, std::uint32_t seed);

}
