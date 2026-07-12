cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage280 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage280_tests
  Tests/test_stage280.cpp
)
target_include_directories(stage280_tests PRIVATE MiniVTK)
target_link_libraries(stage280_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage280_tests COMMAND stage280_tests)

add_executable(stage280_demo
  Demo/main.cpp
)
target_include_directories(stage280_demo PRIVATE MiniVTK)
target_link_libraries(stage280_demo PRIVATE opengl32 glu32 gdi32)