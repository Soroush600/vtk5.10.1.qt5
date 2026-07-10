cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage35 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage35_tests
  Tests/test_stage35.cpp
)
target_include_directories(stage35_tests PRIVATE MiniVTK)
target_link_libraries(stage35_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage35_tests COMMAND stage35_tests ${CMAKE_CURRENT_SOURCE_DIR}/Tests/sample.poly)

add_executable(stage35_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage35_demo PRIVATE MiniVTK)
target_link_libraries(stage35_demo PRIVATE opengl32 glu32 gdi32)
