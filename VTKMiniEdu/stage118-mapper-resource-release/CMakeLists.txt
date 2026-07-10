cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage118 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage118_tests
  Tests/test_stage118.cpp
)
target_include_directories(stage118_tests PRIVATE MiniVTK)
target_link_libraries(stage118_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage118_tests COMMAND stage118_tests)

add_executable(stage118_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage118_demo PRIVATE MiniVTK)
target_link_libraries(stage118_demo PRIVATE opengl32 glu32 gdi32)
