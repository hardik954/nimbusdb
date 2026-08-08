# Minimum CMake version required to understand this file's syntax.
cmake_minimum_required(VERSION 3.16)

# Declares the project name, version, and that we're using C++ (not C).
project(NimbusDB VERSION 0.1.0 LANGUAGES CXX)

# Target C++20, and refuse to silently fall back to an older standard
# or to compiler-specific extensions (keeps our code portable).
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Dependencies ---

# FetchContent lets us pull a dependency's source straight from its Git
# repo at configure time, so the whole team builds against the exact
# same version with zero manual install steps.
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
)

# On Windows, this keeps GoogleTest's runtime library setting consistent
# with the rest of the build. Harmless no-op on Linux; kept for portability.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest spdlog)

# --- Application target ---

# Declares an executable target named "nimbusdb", built from src/main.cpp.
add_executable(nimbusdb src/main.cpp)

# Links our executable against spdlog, so it can #include <spdlog/spdlog.h>.
target_link_libraries(nimbusdb PRIVATE spdlog::spdlog)

# --- Testing setup ---

# Turns on CMake's built-in test runner (CTest) for this project.
enable_testing()

# Pulls in tests/CMakeLists.txt, which defines our test executable.
add_subdirectory(tests)
