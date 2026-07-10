cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage85 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage85_tests
  Tests/test_stage85.cpp
)
target_include_directories(stage85_tests PRIVATE MiniVTK)
target_link_libraries(stage85_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage85_tests COMMAND stage85_tests)

add_executable(stage85_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage85_demo PRIVATE MiniVTK)
target_link_libraries(stage85_demo PRIVATE opengl32 glu32 gdi32)
