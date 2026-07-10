cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage135 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage135_tests
  Tests/test_stage135.cpp
)
target_include_directories(stage135_tests PRIVATE MiniVTK)
target_link_libraries(stage135_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage135_tests COMMAND stage135_tests)

add_executable(stage135_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage135_demo PRIVATE MiniVTK)
target_link_libraries(stage135_demo PRIVATE opengl32 glu32 gdi32)
