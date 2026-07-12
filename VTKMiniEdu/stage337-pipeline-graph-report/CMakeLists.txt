cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage337 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage337_tests
  Tests/test_stage337.cpp
)
target_include_directories(stage337_tests PRIVATE MiniVTK)
target_link_libraries(stage337_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage337_tests COMMAND stage337_tests)

add_executable(stage337_demo
  Demo/main.cpp
)
target_include_directories(stage337_demo PRIVATE MiniVTK)
target_link_libraries(stage337_demo PRIVATE opengl32 glu32 gdi32)