cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage72 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage72_tests
  Tests/test_stage72.cpp
)
target_include_directories(stage72_tests PRIVATE MiniVTK)
target_link_libraries(stage72_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage72_tests COMMAND stage72_tests)

add_executable(stage72_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage72_demo PRIVATE MiniVTK)
target_link_libraries(stage72_demo PRIVATE opengl32 glu32 gdi32)
