cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage159 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage159_tests
  Tests/test_stage159.cpp
)
target_include_directories(stage159_tests PRIVATE MiniVTK)
target_link_libraries(stage159_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage159_tests COMMAND stage159_tests)

add_executable(stage159_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage159_demo PRIVATE MiniVTK)
target_link_libraries(stage159_demo PRIVATE opengl32 glu32 gdi32)
