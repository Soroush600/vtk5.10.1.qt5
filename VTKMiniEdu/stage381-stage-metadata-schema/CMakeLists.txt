cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage381 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage381_tests
  Tests/test_stage381.cpp
)
target_include_directories(stage381_tests PRIVATE MiniVTK)
target_link_libraries(stage381_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage381_tests COMMAND stage381_tests)

add_executable(stage381_demo
  Demo/main.cpp
)
target_include_directories(stage381_demo PRIVATE MiniVTK)
target_link_libraries(stage381_demo PRIVATE opengl32 glu32 gdi32)