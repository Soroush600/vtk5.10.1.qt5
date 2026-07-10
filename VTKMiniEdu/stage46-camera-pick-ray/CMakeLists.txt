cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage46 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage46_tests
  Tests/test_stage46.cpp
)
target_include_directories(stage46_tests PRIVATE MiniVTK)
target_link_libraries(stage46_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage46_tests COMMAND stage46_tests)

add_executable(stage46_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage46_demo PRIVATE MiniVTK)
target_link_libraries(stage46_demo PRIVATE opengl32 glu32 gdi32)
