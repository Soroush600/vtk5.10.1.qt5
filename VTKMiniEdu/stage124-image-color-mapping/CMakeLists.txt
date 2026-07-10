cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage124 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage124_tests
  Tests/test_stage124.cpp
)
target_include_directories(stage124_tests PRIVATE MiniVTK)
target_link_libraries(stage124_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage124_tests COMMAND stage124_tests)

add_executable(stage124_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage124_demo PRIVATE MiniVTK)
target_link_libraries(stage124_demo PRIVATE opengl32 glu32 gdi32)
