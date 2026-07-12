cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage292 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage292_tests
  Tests/test_stage292.cpp
)
target_include_directories(stage292_tests PRIVATE MiniVTK)
target_link_libraries(stage292_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage292_tests COMMAND stage292_tests)

add_executable(stage292_demo
  Demo/main.cpp
)
target_include_directories(stage292_demo PRIVATE MiniVTK)
target_link_libraries(stage292_demo PRIVATE opengl32 glu32 gdi32)