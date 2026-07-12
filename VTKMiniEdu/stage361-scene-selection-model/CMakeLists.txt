cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage361 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage361_tests
  Tests/test_stage361.cpp
)
target_include_directories(stage361_tests PRIVATE MiniVTK)
target_link_libraries(stage361_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage361_tests COMMAND stage361_tests)

add_executable(stage361_demo
  Demo/main.cpp
)
target_include_directories(stage361_demo PRIVATE MiniVTK)
target_link_libraries(stage361_demo PRIVATE opengl32 glu32 gdi32)