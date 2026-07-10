cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage104 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage104_tests
  Tests/test_stage104.cpp
)
target_include_directories(stage104_tests PRIVATE MiniVTK)
target_link_libraries(stage104_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage104_tests COMMAND stage104_tests)

add_executable(stage104_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage104_demo PRIVATE MiniVTK)
target_link_libraries(stage104_demo PRIVATE opengl32 glu32 gdi32)
