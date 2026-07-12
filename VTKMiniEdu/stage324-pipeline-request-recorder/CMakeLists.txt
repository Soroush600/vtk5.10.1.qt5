cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage324 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage324_tests
  Tests/test_stage324.cpp
)
target_include_directories(stage324_tests PRIVATE MiniVTK)
target_link_libraries(stage324_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage324_tests COMMAND stage324_tests)

add_executable(stage324_demo
  Demo/main.cpp
)
target_include_directories(stage324_demo PRIVATE MiniVTK)
target_link_libraries(stage324_demo PRIVATE opengl32 glu32 gdi32)