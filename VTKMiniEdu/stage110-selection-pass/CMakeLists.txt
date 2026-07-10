cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage110 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage110_tests
  Tests/test_stage110.cpp
)
target_include_directories(stage110_tests PRIVATE MiniVTK)
target_link_libraries(stage110_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage110_tests COMMAND stage110_tests)

add_executable(stage110_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage110_demo PRIVATE MiniVTK)
target_link_libraries(stage110_demo PRIVATE opengl32 glu32 gdi32)
