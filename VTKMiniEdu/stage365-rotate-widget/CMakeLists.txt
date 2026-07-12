cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage365 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage365_tests
  Tests/test_stage365.cpp
)
target_include_directories(stage365_tests PRIVATE MiniVTK)
target_link_libraries(stage365_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage365_tests COMMAND stage365_tests)

add_executable(stage365_demo
  Demo/main.cpp
)
target_include_directories(stage365_demo PRIVATE MiniVTK)
target_link_libraries(stage365_demo PRIVATE opengl32 glu32 gdi32)