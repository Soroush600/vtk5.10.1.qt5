cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage266 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage266_tests
  Tests/test_stage266.cpp
)
target_include_directories(stage266_tests PRIVATE MiniVTK)
target_link_libraries(stage266_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage266_tests COMMAND stage266_tests)

add_executable(stage266_demo
  Demo/main.cpp
)
target_include_directories(stage266_demo PRIVATE MiniVTK)
target_link_libraries(stage266_demo PRIVATE opengl32 glu32 gdi32)