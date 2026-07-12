cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage399 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage399_tests
  Tests/test_stage399.cpp
)
target_include_directories(stage399_tests PRIVATE MiniVTK)
target_link_libraries(stage399_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage399_tests COMMAND stage399_tests)

add_executable(stage399_demo
  Demo/main.cpp
)
target_include_directories(stage399_demo PRIVATE MiniVTK)
target_link_libraries(stage399_demo PRIVATE opengl32 glu32 gdi32)