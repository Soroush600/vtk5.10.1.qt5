cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage45 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage45_tests
  Tests/test_stage45.cpp
)
target_include_directories(stage45_tests PRIVATE MiniVTK)
target_link_libraries(stage45_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage45_tests COMMAND stage45_tests)

add_executable(stage45_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage45_demo PRIVATE MiniVTK)
target_link_libraries(stage45_demo PRIVATE opengl32 glu32 gdi32)
