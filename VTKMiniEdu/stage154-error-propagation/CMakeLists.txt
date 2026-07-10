cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage154 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage154_tests
  Tests/test_stage154.cpp
)
target_include_directories(stage154_tests PRIVATE MiniVTK)
target_link_libraries(stage154_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage154_tests COMMAND stage154_tests)

add_executable(stage154_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage154_demo PRIVATE MiniVTK)
target_link_libraries(stage154_demo PRIVATE opengl32 glu32 gdi32)
