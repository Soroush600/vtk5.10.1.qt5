cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage313 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage313_tests
  Tests/test_stage313.cpp
)
target_include_directories(stage313_tests PRIVATE MiniVTK)
target_link_libraries(stage313_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage313_tests COMMAND stage313_tests)

add_executable(stage313_demo
  Demo/main.cpp
)
target_include_directories(stage313_demo PRIVATE MiniVTK)
target_link_libraries(stage313_demo PRIVATE opengl32 glu32 gdi32)