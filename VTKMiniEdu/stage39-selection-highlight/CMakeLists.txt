cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage39 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage39_tests
  Tests/test_stage39.cpp
)
target_include_directories(stage39_tests PRIVATE MiniVTK)
target_link_libraries(stage39_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage39_tests COMMAND stage39_tests)

add_executable(stage39_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage39_demo PRIVATE MiniVTK)
target_link_libraries(stage39_demo PRIVATE opengl32 glu32 gdi32)
