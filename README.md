# C++23 Polymorphic Memory Engine

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/23)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](https://opensource.org/licenses/MIT)
[![Build Status](https://img.shields.io/badge/Build-Passing-brightgreen.svg?style=flat-square)](https://github.com/alekzandren/cpp23-polymorphic-memory-engine)
[![Version](https://img.shields.io/badge/Version-1.0.0-blueviolet.svg?style=flat-square)](https://github.com/alekzandren/cpp23-polymorphic-memory-engine)
[![CMake](https://img.shields.io/badge/CMake-3.28%2B-064F8C.svg?style=flat-square&logo=cmake&logoColor=white)](https://cmake.org/)
[![Category: Low-Level Security](https://img.shields.io/badge/Category-Low--Level%20Security-red.svg?style=flat-square)](https://github.com/alekzandren/cpp23-polymorphic-memory-engine)

An educational cross-platform demonstration of **in-memory polymorphic data mutation**, page protection management, and secure memory sanitization implemented using modern **C++23** features (`std::span`, `std::expected`).
**Educational Disclaimer**: This project is designed purely for educational and research purposes to study binary mechanics, memory layout manipulation, and defense-in-depth concepts.

---

## Features
* **Modern C++23 Standard**: Demonstrates idiomatic use of `std::span` for zero-cost non-owning views and `std::expected` for type-safe system error handling without exceptions.
* **Cross-Platform Memory Management**: Unified interface wrapping platform-specific protection APIs:
* **Windows**: `VirtualProtect` (`PAGE_READWRITE`, `PAGE_EXECUTE_READWRITE`).
* **Linux**: `mprotect` with automatic page-boundary alignment calculation (`sysconf(_SC_PAGESIZE)`).
* **Dynamic Mutation Protocol**: In-memory decryption, payload transformation with dynamic key rotation, and signature modification.
* **Secure Memory Sanitization**: Uses `std::ranges::fill` for explicit payload scrubbing before process termination.

---

## Tech Stack & Architecture
```Plaintext
PolymorphicEngine/
├── CMakeLists.txt              # Build configuration requiring C++23
├── include/
│   ├── MemoryProtection.hpp    # Memory protection abstractions & C++23 API
│   └── PolymorphicPayload.hpp   # In-memory XOR & shift mutation logic
└── src/
    ├── MemoryProtection.cpp    # Win32/POSIX system call implementations
    ├── PolymorphicPayload.cpp  # Payload wrapper & safe wiping implementation
    └── main.cpp                # Execution flow demonstration
```

---

## Requirements
* **C++23 Compiler**: GCC 13+, Clang 16+, or MSVC 2022+
* **Build System**: CMake 3.28+
* **IDE**: CLion, VS Code, or Visual Studio 2022

---

## Building & Running
**Using CLion**
1. Clone or open the project folder in CLion (`File` -> `Open...`).
2. Ensure your CMake Toolchain points to a compiler supporting C++23.
3. Build and Run (`Shift + F10` / `Ctrl + F9`).

---

## Command Line (CMake)
```Bash
# Clone the repository
git clone https://github.com/your-username/cpp23-polymorphic-memory-engine.git
cd cpp23-polymorphic-memory-engine

# Configure the build directory
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build the executable
cmake --build build

# Run the binary
./build/PolymorphicEngine        # Linux / macOS
# or
.\build\Release\PolymorphicEngine.exe # Windows
```

---

## How It Works
```Plaintext
┌──────┬──────────────────────────────────────────┬────────────────────────────────────────────────────────────────┐
│ Step │ Execution Phase                          │ Memory State & Operation                                       │
├──────┼──────────────────────────────────────────┼────────────────────────────────────────────────────────────────┤
│  01  │ Initial State                            │ Payload is encrypted in standard data segment (.data).         │
│  02  │ Protection Shift (ReadWrite)             │ Invokes VirtualProtect / mprotect to enable write access.      │
│  03  │ In-Place Decryption                      │ Applies initial key transformation to yield plaintext string.  │
│  04  │ Payload Execution                        │ Data is safely read and processed in memory.                   │
│  05  │ Dynamic Mutation (Polymorphic Re-encrypt) │ Re-encrypts payload using a fresh random key (std::mt19937).    │
│  06  │ Restore Protection                       │ Memory page access rights revert to initial safe flags.        │
│  07  │ Secure Sanitization                       │ Temporarily unlocks RW access and wipes memory with zeros.     │
└──────┴──────────────────────────────────────────┴────────────────────────────────────────────────────────────────┘
```
1. **Page Permissions**: By default, static read-only buffers cannot be modified at runtime. The engine uses system primitives to temporarily switch memory pages to `ReadWrite`.
2. **In-place Transformation**: Payload bytes are mutated using layered XOR and position-dependent offsets directly within process memory.
3. **Key Rotation**: After usage, the payload is immediately re-encrypted with a freshly generated random key via `<random>` engine (`std::mt19937`), altering its memory footprint/signature.
4. **Cleanup**: Original page access controls are restored, and the buffer is zeroized prior to release.

---

## License
Distributed under the MIT License. See `LICENSE` for more information.
