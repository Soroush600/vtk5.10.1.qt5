cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage150 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage150_tests
  Tests/test_stage150.cpp
)
target_include_directories(stage150_tests PRIVATE MiniVTK)
target_link_libraries(stage150_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage150_tests COMMAND stage150_tests)

add_executable(stage150_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage150_demo PRIVATE MiniVTK)
target_link_libraries(stage150_demo PRIVATE opengl32 glu32 gdi32)
