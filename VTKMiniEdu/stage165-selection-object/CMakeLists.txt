cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage165 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage165_tests
  Tests/test_stage165.cpp
)
target_include_directories(stage165_tests PRIVATE MiniVTK)
target_link_libraries(stage165_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage165_tests COMMAND stage165_tests)

add_executable(stage165_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage165_demo PRIVATE MiniVTK)
target_link_libraries(stage165_demo PRIVATE opengl32 glu32 gdi32)
