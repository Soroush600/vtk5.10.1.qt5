cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage191 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage191_tests
  Tests/test_stage191.cpp
)
target_include_directories(stage191_tests PRIVATE MiniVTK)
target_link_libraries(stage191_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage191_tests COMMAND stage191_tests)

add_executable(stage191_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage191_demo PRIVATE MiniVTK)
target_link_libraries(stage191_demo PRIVATE opengl32 glu32 gdi32)
