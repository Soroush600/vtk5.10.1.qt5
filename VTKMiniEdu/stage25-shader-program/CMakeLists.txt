cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage25 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage25_tests
  Tests/test_stage25.cpp
)
target_include_directories(stage25_tests PRIVATE MiniVTK)
target_link_libraries(stage25_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage25_tests COMMAND stage25_tests)

add_executable(stage25_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage25_demo PRIVATE MiniVTK)
target_link_libraries(stage25_demo PRIVATE opengl32 glu32 gdi32)
