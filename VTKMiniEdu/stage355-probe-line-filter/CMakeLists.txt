cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage355 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage355_tests
  Tests/test_stage355.cpp
)
target_include_directories(stage355_tests PRIVATE MiniVTK)
target_link_libraries(stage355_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage355_tests COMMAND stage355_tests)

add_executable(stage355_demo
  Demo/main.cpp
)
target_include_directories(stage355_demo PRIVATE MiniVTK)
target_link_libraries(stage355_demo PRIVATE opengl32 glu32 gdi32)