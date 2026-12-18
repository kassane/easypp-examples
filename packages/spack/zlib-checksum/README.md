# CRC32 with Spack

Load the cluster's Spack module or put `spack` on PATH. On a node where
building software is allowed, run `easypp run --release`. The first run
can take several minutes while Spack prepares its tools. Easypp creates a
Spack environment under `build/deps/` and discovers zlib through its view.

The program checks the standard CRC32 test vector and prints
`CRC32 = cbf43926`. To check reuse, run
`easypp run --release --no-provision`.
