# pb-study

Study project following Programming Bitcoin by Jimmy Song (O'Reilly, 2019), but naively written in C++.

## Requirements

| Dependency | Version | Needed for |
|---|---|---|
| C++ compiler | GCC 13+ or Clang 17+ (C++20 with `<format>`) | building |
| CMake | 3.24+ | building |
| OpenSSL development files | 3.0+ | SHA-256, RIPEMD-160, HMAC, secure random bytes |
| Boost (Multiprecision) | 1.74+ | 256-bit integer arithmetic |

### OpenSSL (must be installed)

CMake cannot download OpenSSL, so install it first:

```bash
# Debian / Ubuntu
sudo apt install libssl-dev

# Fedora
sudo dnf install openssl-devel

# macOS (Homebrew)
brew install openssl
```

### Boost (optional to install)

Boost is found on the system if present. If it isn't, CMake downloads it on the first configure, which needs an internet connection and can take a few minutes. To skip the download:

```bash
# Debian / Ubuntu
sudo apt install libboost-dev

# Fedora
sudo dnf install boost-devel

# macOS (Homebrew)
brew install boost
```

### Build and test

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

If configuration fails with "OpenSSL development files not found", install the OpenSSL package above and rerun the first command.
