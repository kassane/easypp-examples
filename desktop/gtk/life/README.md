# Life: a GTK4 + OpenMP + std::thread smoke test for easypp

Conway's Game of Life in a GTK4 window. It is here to prove that one easypp
project can combine GTK4, OpenMP and threads without any configuration:

- `life`: each generation is computed with `#pragma omp parallel for` and a
  `reduction`. easypp sees the pragma and adds `-fopenmp`.
- `simulation`: the game runs on its own `std::thread`. It computes outside its
  mutex, so the window never waits for a generation.
- `view`: cairo drawing, used both by the window and by the headless PNG mode.
- `src/bin/life.cpp`: the GTK4 user interface.

```sh
easypp run life                                        # open the window
easypp run life -- --smoke 3 --screenshot shot.png     # play 3 s, save the window, quit
easypp run life -- --headless 2000 --png board.png     # no display needed
OMP_NUM_THREADS=1 build/debug/bin/life --headless 2000 # compare thread counts
easypp test                                            # rules, OpenMP == serial, threading
```

Window keys: Space play/pause, S or Right step, R random, G glider gun, C clear.
Click or drag on the board to draw cells.

## Documentation

With Doxygen on `PATH`, run these commands from this directory.

```sh
easypp doc --config docs/Doxyfile
easypp doc --tests
```

Open `build/doc/html/index.html` to follow a glider across the board. The
`@mainpage` in [glider.dox](docs/glider.dox) pulls two `@snippet` blocks
from [life_test.cpp](src/tests/life_test.cpp), so the guide shows the code
that `easypp test` runs. Open `build/doc-tests/html/files.html` and choose
`life_test.cpp` for the individual checks, including the comparison between
OpenMP and serial execution. Generating either site needs no GTK installation.
