cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage38 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage38_tests
  Tests/test_stage38.cpp
)
target_include_directories(stage38_tests PRIVATE MiniVTK)
target_link_libraries(stage38_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage38_tests COMMAND stage38_tests ${CMAKE_CURRENT_BINARY_DIR}/roundtrip.poly)

add_executable(stage38_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage38_demo PRIVATE MiniVTK)
target_link_libraries(stage38_demo PRIVATE opengl32 glu32 gdi32)
