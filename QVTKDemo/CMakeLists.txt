cmake_minimum_required(VERSION 3.5)

project(QVTKDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(VTK_DIR "D:/VTKITK/VTK510/bin-qt5-qvtk/lib/vtk-5.10" CACHE PATH "VTK 5.10 install CMake directory")
set(Qt5_DIR "C:/Qt/5.15.2/mingw81_64/lib/cmake/Qt5" CACHE PATH "Qt5 CMake directory")

find_package(Qt5 5.15 REQUIRED COMPONENTS Widgets OpenGL Sql)
find_package(VTK REQUIRED)
include(${VTK_USE_FILE})

add_executable(QVTKDemo
  main.cpp
)

target_link_libraries(QVTKDemo
  PRIVATE
    Qt5::Widgets
    Qt5::OpenGL
    Qt5::Sql
    QVTK
    vtkWidgets
    vtkHybrid
    vtkRendering
    vtkGraphics
    vtkFiltering
    vtkCommon
)
