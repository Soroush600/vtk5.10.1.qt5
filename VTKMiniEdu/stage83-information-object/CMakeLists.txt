cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage83 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage83_tests
  Tests/test_stage83.cpp
)
target_include_directories(stage83_tests PRIVATE MiniVTK)
target_link_libraries(stage83_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage83_tests COMMAND stage83_tests)

add_executable(stage83_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage83_demo PRIVATE MiniVTK)
target_link_libraries(stage83_demo PRIVATE opengl32 glu32 gdi32)
