cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage328 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage328_tests
  Tests/test_stage328.cpp
)
target_include_directories(stage328_tests PRIVATE MiniVTK)
target_link_libraries(stage328_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage328_tests COMMAND stage328_tests)

add_executable(stage328_demo
  Demo/main.cpp
)
target_include_directories(stage328_demo PRIVATE MiniVTK)
target_link_libraries(stage328_demo PRIVATE opengl32 glu32 gdi32)