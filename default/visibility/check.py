"""Test installed libraries and deliberate mistakes in disposable project copies."""

import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
PROJECTS = sorted(p.name for p in HERE.iterdir() if (p / "src").is_dir())
PRIVATE = ("api.h includes private header", "private/detail.h")
ABI = ("incompatible ABI settings", "-fshort-enums", "-fno-short-enums")
ERRORS = {
    "macro-header": PRIVATE,
    "macro-sdk-private": PRIVATE,
    "conflicting-abi": (*ABI, "othersdk", "probesdk"),
    "client-override": (*ABI, "client.cpp"),
}


def run(cwd, env, *args, error=None):
    command = list(map(str, args))
    result = subprocess.run(
        command,
        cwd=cwd,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        timeout=120,
    )
    if error is None:
        if result.returncode == 0:
            return result.stdout
    elif result.returncode == 1 and all(word in result.stdout for word in error):
        return
    raise SystemExit(f"Unexpected result from {shlex.join(command)}\n{result.stdout}")


def check(work, name, linkage, backend):
    root = work / name
    example = HERE / name
    # Copy sources only. Ignore local build products and exported CMake files.
    shutil.copytree(
        example / "src", root / "src", ignore=shutil.ignore_patterns("CMakeLists.txt")
    )
    prefix = work / "prefix"
    sdk = work / "sdk"
    env = dict(
        os.environ, CC="clang", CXX="clang++", LD_LIBRARY_PATH=str(prefix / "lib")
    )
    for var in (
        "DESTDIR",
        "CFLAGS",
        "CXXFLAGS",
        "CPPFLAGS",
        "LDFLAGS",
        "EASYPP_HEADER_PROVIDERS",
    ):
        env.pop(var, None)
    if name == "moved-sdk":
        # Turn the internal codec into a separately installed static dependency.
        codec = work / "codec"
        (codec / "src/libs").mkdir(parents=True)
        (root / "src/libs/probesdk").rename(codec / "src/libs/probesdk")
        run(
            codec,
            env,
            "easypp",
            "install",
            "--release",
            "--linkage",
            "static",
            "--prefix",
            sdk,
        )
        pc = "lib/pkgconfig"
    else:
        if (example / "sdk").is_dir():
            shutil.copytree(example / "sdk", root / "sdk")
        sdk = root / "sdk"
        pc = "pc"
    env["PKG_CONFIG_PATH"] = str(sdk / pc)
    if backend == "native":
        command = ["easypp", "install", "--release", "--prefix", prefix]
    else:
        command = ["easypp", "export-cmake", "--force"]
    command.extend(["--linkage", linkage])

    if (example / "broken").is_dir():
        bad = work / "broken"
        shutil.copytree(root, bad)
        shutil.copytree(example / "broken", bad, dirs_exist_ok=True)
        run(
            bad,
            dict(env, PKG_CONFIG_PATH=str(bad / "sdk/pc")),
            *command,
            error=ERRORS[name],
        )
        if prefix.exists():
            raise SystemExit("Broken project left a partial installation")

    run(root, env, *command)
    if backend == "cmake":
        run(
            root,
            env,
            "cmake",
            "-S",
            ".",
            "-B",
            "export",
            "-G",
            "Ninja",
            "-DCMAKE_BUILD_TYPE=Release",
            "-DCMAKE_INSTALL_LIBDIR=lib",
            f"-DCMAKE_INSTALL_PREFIX={prefix}",
        )
        run(root, env, "cmake", "--build", "export", "--target", "install")
    if name == "moved-sdk":
        sdk = sdk.rename(work / "relocated")
    env["PKG_CONFIG_PATH"] = f"{prefix}/lib/pkgconfig:{sdk / pc}"
    run(work, env, prefix / "bin/client")

    # Compile a fresh client using only the installed package's usage requirements.
    shutil.copyfile(root / "src/bin/client.cpp", work / "client.cpp")
    flags = run(work, env, "pkg-config", "--cflags", "--libs", "api")
    run(work, env, "clang++", "client.cpp", *shlex.split(flags), "-o", "pc-client")
    run(work, env, "./pc-client")

    package = name.replace("-", "_")
    (work / "CMakeLists.txt").write_text(f"""cmake_minimum_required(VERSION 3.25)
project(consumer CXX)
find_package({package} CONFIG REQUIRED)
add_executable(client client.cpp)
target_link_libraries(client PRIVATE {package}::api)
""")
    run(
        work,
        env,
        "cmake",
        "-S",
        ".",
        "-B",
        "out",
        "-G",
        "Ninja",
        f"-DCMAKE_PREFIX_PATH={prefix}",
    )
    run(work, env, "cmake", "--build", "out")
    run(work, env, "./out/client")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--case", choices=PROJECTS)
    parser.add_argument("--backend", choices=["native", "cmake"], default="native")
    args = parser.parse_args()
    for name in [args.case] if args.case else PROJECTS:
        for linkage in ["static", "shared"]:
            print(name, linkage, args.backend, flush=True)
            with tempfile.TemporaryDirectory() as work:
                check(Path(work), name, linkage, args.backend)
    print("All checks passed.")


if __name__ == "__main__":
    main()
