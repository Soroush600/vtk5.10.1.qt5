cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage106 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage106_tests
  Tests/test_stage106.cpp
)
target_include_directories(stage106_tests PRIVATE MiniVTK)
target_link_libraries(stage106_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage106_tests COMMAND stage106_tests)

add_executable(stage106_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage106_demo PRIVATE MiniVTK)
target_link_libraries(stage106_demo PRIVATE opengl32 glu32 gdi32)
