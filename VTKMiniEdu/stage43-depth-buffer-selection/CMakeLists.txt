cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage43 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage43_tests
  Tests/test_stage43.cpp
)
target_include_directories(stage43_tests PRIVATE MiniVTK)
target_link_libraries(stage43_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage43_tests COMMAND stage43_tests)

add_executable(stage43_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage43_demo PRIVATE MiniVTK)
target_link_libraries(stage43_demo PRIVATE opengl32 glu32 gdi32)
