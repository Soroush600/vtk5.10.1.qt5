cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage373 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage373_tests
  Tests/test_stage373.cpp
)
target_include_directories(stage373_tests PRIVATE MiniVTK)
target_link_libraries(stage373_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage373_tests COMMAND stage373_tests)

add_executable(stage373_demo
  Demo/main.cpp
)
target_include_directories(stage373_demo PRIVATE MiniVTK)
target_link_libraries(stage373_demo PRIVATE opengl32 glu32 gdi32)