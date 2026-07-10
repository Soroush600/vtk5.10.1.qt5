cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage172 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage172_tests
  Tests/test_stage172.cpp
)
target_include_directories(stage172_tests PRIVATE MiniVTK)
target_link_libraries(stage172_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage172_tests COMMAND stage172_tests)

add_executable(stage172_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage172_demo PRIVATE MiniVTK)
target_link_libraries(stage172_demo PRIVATE opengl32 glu32 gdi32)
