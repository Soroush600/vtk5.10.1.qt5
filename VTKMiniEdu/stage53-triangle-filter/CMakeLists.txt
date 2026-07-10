cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage53 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage53_tests
  Tests/test_stage53.cpp
)
target_include_directories(stage53_tests PRIVATE MiniVTK)
target_link_libraries(stage53_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage53_tests COMMAND stage53_tests)

add_executable(stage53_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage53_demo PRIVATE MiniVTK)
target_link_libraries(stage53_demo PRIVATE opengl32 glu32 gdi32)
