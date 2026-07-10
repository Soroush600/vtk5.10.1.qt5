cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage185 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage185_tests
  Tests/test_stage185.cpp
)
target_include_directories(stage185_tests PRIVATE MiniVTK)
target_link_libraries(stage185_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage185_tests COMMAND stage185_tests)

add_executable(stage185_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage185_demo PRIVATE MiniVTK)
target_link_libraries(stage185_demo PRIVATE opengl32 glu32 gdi32)
