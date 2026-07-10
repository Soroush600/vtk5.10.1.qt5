cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage134 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage134_tests
  Tests/test_stage134.cpp
)
target_include_directories(stage134_tests PRIVATE MiniVTK)
target_link_libraries(stage134_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage134_tests COMMAND stage134_tests)

add_executable(stage134_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage134_demo PRIVATE MiniVTK)
target_link_libraries(stage134_demo PRIVATE opengl32 glu32 gdi32)
