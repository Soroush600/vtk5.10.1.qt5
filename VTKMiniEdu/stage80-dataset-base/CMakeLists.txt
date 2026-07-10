cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage80 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage80_tests
  Tests/test_stage80.cpp
)
target_include_directories(stage80_tests PRIVATE MiniVTK)
target_link_libraries(stage80_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage80_tests COMMAND stage80_tests)

add_executable(stage80_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage80_demo PRIVATE MiniVTK)
target_link_libraries(stage80_demo PRIVATE opengl32 glu32 gdi32)
