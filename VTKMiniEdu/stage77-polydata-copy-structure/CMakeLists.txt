cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage77 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage77_tests
  Tests/test_stage77.cpp
)
target_include_directories(stage77_tests PRIVATE MiniVTK)
target_link_libraries(stage77_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage77_tests COMMAND stage77_tests)

add_executable(stage77_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage77_demo PRIVATE MiniVTK)
target_link_libraries(stage77_demo PRIVATE opengl32 glu32 gdi32)
