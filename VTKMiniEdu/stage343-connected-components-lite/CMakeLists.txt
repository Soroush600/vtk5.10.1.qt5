cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage343 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage343_tests
  Tests/test_stage343.cpp
)
target_include_directories(stage343_tests PRIVATE MiniVTK)
target_link_libraries(stage343_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage343_tests COMMAND stage343_tests)

add_executable(stage343_demo
  Demo/main.cpp
)
target_include_directories(stage343_demo PRIVATE MiniVTK)
target_link_libraries(stage343_demo PRIVATE opengl32 glu32 gdi32)