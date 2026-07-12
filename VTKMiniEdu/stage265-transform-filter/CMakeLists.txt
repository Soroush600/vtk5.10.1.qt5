cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage265 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage265_tests
  Tests/test_stage265.cpp
)
target_include_directories(stage265_tests PRIVATE MiniVTK)
target_link_libraries(stage265_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage265_tests COMMAND stage265_tests)

add_executable(stage265_demo
  Demo/main.cpp
)
target_include_directories(stage265_demo PRIVATE MiniVTK)
target_link_libraries(stage265_demo PRIVATE opengl32 glu32 gdi32)