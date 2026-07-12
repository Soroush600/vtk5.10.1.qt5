cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage303 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage303_tests
  Tests/test_stage303.cpp
)
target_include_directories(stage303_tests PRIVATE MiniVTK)
target_link_libraries(stage303_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage303_tests COMMAND stage303_tests)

add_executable(stage303_demo
  Demo/main.cpp
)
target_include_directories(stage303_demo PRIVATE MiniVTK)
target_link_libraries(stage303_demo PRIVATE opengl32 glu32 gdi32)