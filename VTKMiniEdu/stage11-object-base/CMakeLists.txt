cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage11_tests
  Tests/test_stage11.cpp
)
target_include_directories(stage11_tests PRIVATE MiniVTK)
add_test(NAME stage11_tests COMMAND stage11_tests)

add_executable(stage11_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage11_demo PRIVATE MiniVTK)
target_link_libraries(stage11_demo PRIVATE opengl32 glu32 gdi32)
