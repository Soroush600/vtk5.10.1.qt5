cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage314 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage314_tests
  Tests/test_stage314.cpp
)
target_include_directories(stage314_tests PRIVATE MiniVTK)
target_link_libraries(stage314_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage314_tests COMMAND stage314_tests)

add_executable(stage314_demo
  Demo/main.cpp
)
target_include_directories(stage314_demo PRIVATE MiniVTK)
target_link_libraries(stage314_demo PRIVATE opengl32 glu32 gdi32)