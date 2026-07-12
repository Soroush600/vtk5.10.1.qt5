cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage288 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage288_tests
  Tests/test_stage288.cpp
)
target_include_directories(stage288_tests PRIVATE MiniVTK)
target_link_libraries(stage288_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage288_tests COMMAND stage288_tests)

add_executable(stage288_demo
  Demo/main.cpp
)
target_include_directories(stage288_demo PRIVATE MiniVTK)
target_link_libraries(stage288_demo PRIVATE opengl32 glu32 gdi32)