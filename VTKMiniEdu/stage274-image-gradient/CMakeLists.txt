cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage274 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage274_tests
  Tests/test_stage274.cpp
)
target_include_directories(stage274_tests PRIVATE MiniVTK)
target_link_libraries(stage274_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage274_tests COMMAND stage274_tests)

add_executable(stage274_demo
  Demo/main.cpp
)
target_include_directories(stage274_demo PRIVATE MiniVTK)
target_link_libraries(stage274_demo PRIVATE opengl32 glu32 gdi32)