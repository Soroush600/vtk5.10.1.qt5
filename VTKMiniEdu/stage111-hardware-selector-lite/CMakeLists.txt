cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage111 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage111_tests
  Tests/test_stage111.cpp
)
target_include_directories(stage111_tests PRIVATE MiniVTK)
target_link_libraries(stage111_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage111_tests COMMAND stage111_tests)

add_executable(stage111_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage111_demo PRIVATE MiniVTK)
target_link_libraries(stage111_demo PRIVATE opengl32 glu32 gdi32)
