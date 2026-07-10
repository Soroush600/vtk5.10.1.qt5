cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage54 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage54_tests
  Tests/test_stage54.cpp
)
target_include_directories(stage54_tests PRIVATE MiniVTK)
target_link_libraries(stage54_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage54_tests COMMAND stage54_tests)

add_executable(stage54_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage54_demo PRIVATE MiniVTK)
target_link_libraries(stage54_demo PRIVATE opengl32 glu32 gdi32)
