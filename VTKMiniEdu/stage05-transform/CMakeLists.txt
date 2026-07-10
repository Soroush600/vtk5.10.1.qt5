cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage05_tests
  Tests/test_stage05.cpp
)
target_include_directories(stage05_tests PRIVATE MiniVTK)
add_test(NAME stage05_tests COMMAND stage05_tests)

add_executable(stage05_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage05_demo PRIVATE MiniVTK)
target_link_libraries(stage05_demo PRIVATE opengl32 glu32 gdi32)
