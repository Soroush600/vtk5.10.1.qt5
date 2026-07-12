cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage323 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage323_tests
  Tests/test_stage323.cpp
)
target_include_directories(stage323_tests PRIVATE MiniVTK)
target_link_libraries(stage323_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage323_tests COMMAND stage323_tests)

add_executable(stage323_demo
  Demo/main.cpp
)
target_include_directories(stage323_demo PRIVATE MiniVTK)
target_link_libraries(stage323_demo PRIVATE opengl32 glu32 gdi32)