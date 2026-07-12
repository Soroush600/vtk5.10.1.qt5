cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage268 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage268_tests
  Tests/test_stage268.cpp
)
target_include_directories(stage268_tests PRIVATE MiniVTK)
target_link_libraries(stage268_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage268_tests COMMAND stage268_tests)

add_executable(stage268_demo
  Demo/main.cpp
)
target_include_directories(stage268_demo PRIVATE MiniVTK)
target_link_libraries(stage268_demo PRIVATE opengl32 glu32 gdi32)