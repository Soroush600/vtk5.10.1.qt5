cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage170 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage170_tests
  Tests/test_stage170.cpp
)
target_include_directories(stage170_tests PRIVATE MiniVTK)
target_link_libraries(stage170_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage170_tests COMMAND stage170_tests)

add_executable(stage170_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage170_demo PRIVATE MiniVTK)
target_link_libraries(stage170_demo PRIVATE opengl32 glu32 gdi32)
