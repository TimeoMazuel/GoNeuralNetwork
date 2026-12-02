## Source: Predito Maynard-zhang
cmake_minimum_required(VERSION 3.16)
project(GoNeuralNetwork LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.2
  GIT_SHALLOW    TRUE
)
# Windows note: keeps GoogleTest's runtime library setting consistent with
# the rest of the workspace so linking doesn't fail on MSVC.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

## Source: Timeo Mazuel
add_subdirectory(src)
add_subdirectory(tests)