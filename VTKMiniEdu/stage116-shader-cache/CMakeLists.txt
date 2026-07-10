cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage116 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage116_tests
  Tests/test_stage116.cpp
)
target_include_directories(stage116_tests PRIVATE MiniVTK)
target_link_libraries(stage116_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage116_tests COMMAND stage116_tests)

add_executable(stage116_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage116_demo PRIVATE MiniVTK)
target_link_libraries(stage116_demo PRIVATE opengl32 glu32 gdi32)
