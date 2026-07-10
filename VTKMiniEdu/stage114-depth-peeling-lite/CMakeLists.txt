cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage114 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage114_tests
  Tests/test_stage114.cpp
)
target_include_directories(stage114_tests PRIVATE MiniVTK)
target_link_libraries(stage114_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage114_tests COMMAND stage114_tests)

add_executable(stage114_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage114_demo PRIVATE MiniVTK)
target_link_libraries(stage114_demo PRIVATE opengl32 glu32 gdi32)
