cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage139 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage139_tests
  Tests/test_stage139.cpp
)
target_include_directories(stage139_tests PRIVATE MiniVTK)
target_link_libraries(stage139_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage139_tests COMMAND stage139_tests)

add_executable(stage139_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage139_demo PRIVATE MiniVTK)
target_link_libraries(stage139_demo PRIVATE opengl32 glu32 gdi32)
