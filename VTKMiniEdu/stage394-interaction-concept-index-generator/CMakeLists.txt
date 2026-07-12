cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage394 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage394_tests
  Tests/test_stage394.cpp
)
target_include_directories(stage394_tests PRIVATE MiniVTK)
target_link_libraries(stage394_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage394_tests COMMAND stage394_tests)

add_executable(stage394_demo
  Demo/main.cpp
)
target_include_directories(stage394_demo PRIVATE MiniVTK)
target_link_libraries(stage394_demo PRIVATE opengl32 glu32 gdi32)