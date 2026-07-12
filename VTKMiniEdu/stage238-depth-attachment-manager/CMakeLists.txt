cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage238 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage238_tests
  Tests/test_stage238.cpp
)
target_include_directories(stage238_tests PRIVATE MiniVTK)
target_link_libraries(stage238_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage238_tests COMMAND stage238_tests)

add_executable(stage238_demo
  Demo/main.cpp
)
target_include_directories(stage238_demo PRIVATE MiniVTK)
target_link_libraries(stage238_demo PRIVATE opengl32 glu32 gdi32)