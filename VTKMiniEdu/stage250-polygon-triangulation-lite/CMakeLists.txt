cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage250 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage250_tests
  Tests/test_stage250.cpp
)
target_include_directories(stage250_tests PRIVATE MiniVTK)
target_link_libraries(stage250_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage250_tests COMMAND stage250_tests)

add_executable(stage250_demo
  Demo/main.cpp
)
target_include_directories(stage250_demo PRIVATE MiniVTK)
target_link_libraries(stage250_demo PRIVATE opengl32 glu32 gdi32)