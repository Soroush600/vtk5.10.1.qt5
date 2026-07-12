cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage357 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage357_tests
  Tests/test_stage357.cpp
)
target_include_directories(stage357_tests PRIVATE MiniVTK)
target_link_libraries(stage357_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage357_tests COMMAND stage357_tests)

add_executable(stage357_demo
  Demo/main.cpp
)
target_include_directories(stage357_demo PRIVATE MiniVTK)
target_link_libraries(stage357_demo PRIVATE opengl32 glu32 gdi32)