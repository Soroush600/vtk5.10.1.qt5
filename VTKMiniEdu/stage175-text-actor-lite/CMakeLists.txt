cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage175 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage175_tests
  Tests/test_stage175.cpp
)
target_include_directories(stage175_tests PRIVATE MiniVTK)
target_link_libraries(stage175_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage175_tests COMMAND stage175_tests)

add_executable(stage175_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage175_demo PRIVATE MiniVTK)
target_link_libraries(stage175_demo PRIVATE opengl32 glu32 gdi32)
