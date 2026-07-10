cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage24 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage24_tests
  Tests/test_stage24.cpp
)
target_include_directories(stage24_tests PRIVATE MiniVTK)
target_link_libraries(stage24_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage24_tests COMMAND stage24_tests)

add_executable(stage24_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage24_demo PRIVATE MiniVTK)
target_link_libraries(stage24_demo PRIVATE opengl32 glu32 gdi32)
