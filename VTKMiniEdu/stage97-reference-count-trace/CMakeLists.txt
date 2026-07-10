cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage97 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage97_tests
  Tests/test_stage97.cpp
)
target_include_directories(stage97_tests PRIVATE MiniVTK)
target_link_libraries(stage97_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage97_tests COMMAND stage97_tests)

add_executable(stage97_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage97_demo PRIVATE MiniVTK)
target_link_libraries(stage97_demo PRIVATE opengl32 glu32 gdi32)
