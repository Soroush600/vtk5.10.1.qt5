cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage179 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage179_tests
  Tests/test_stage179.cpp
)
target_include_directories(stage179_tests PRIVATE MiniVTK)
target_link_libraries(stage179_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage179_tests COMMAND stage179_tests)

add_executable(stage179_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage179_demo PRIVATE MiniVTK)
target_link_libraries(stage179_demo PRIVATE opengl32 glu32 gdi32)
