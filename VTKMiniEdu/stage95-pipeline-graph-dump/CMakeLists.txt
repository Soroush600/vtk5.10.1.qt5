cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage95 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage95_tests
  Tests/test_stage95.cpp
)
target_include_directories(stage95_tests PRIVATE MiniVTK)
target_link_libraries(stage95_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage95_tests COMMAND stage95_tests)

add_executable(stage95_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage95_demo PRIVATE MiniVTK)
target_link_libraries(stage95_demo PRIVATE opengl32 glu32 gdi32)
