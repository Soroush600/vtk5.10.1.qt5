cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage129 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage129_tests
  Tests/test_stage129.cpp
)
target_include_directories(stage129_tests PRIVATE MiniVTK)
target_link_libraries(stage129_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage129_tests COMMAND stage129_tests)

add_executable(stage129_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage129_demo PRIVATE MiniVTK)
target_link_libraries(stage129_demo PRIVATE opengl32 glu32 gdi32)
