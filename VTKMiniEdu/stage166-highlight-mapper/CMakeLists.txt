cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage166 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage166_tests
  Tests/test_stage166.cpp
)
target_include_directories(stage166_tests PRIVATE MiniVTK)
target_link_libraries(stage166_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage166_tests COMMAND stage166_tests)

add_executable(stage166_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage166_demo PRIVATE MiniVTK)
target_link_libraries(stage166_demo PRIVATE opengl32 glu32 gdi32)
