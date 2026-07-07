# VTK 5.10.1 Qt4/Qt5 Compatible Build

This repository contains a modified VTK 5.10.1 source tree with Qt4/Qt5 compatibility and CardioFlow-oriented build reduction.

Supported targets:

- Qt 5.15.2 + MinGW 8.1 64-bit
- Qt 4.8.5 + Visual Studio 2010 x64
- QVTK embedded rendering and interaction inside a Qt widget
- CardioFlow core DLL mode with fewer runtime VTK DLLs

## Main Options

```cmake
VTK_USE_QT=ON
VTK_USE_QT5=ON|OFF
VTK_CARDIOFLOW_CORE_DLL=ON
```

- `VTK_USE_QT5=ON`: use Qt5. This is the default path.
- `VTK_USE_QT5=OFF`: use Qt4.
- `VTK_CARDIOFLOW_CORE_DLL=ON`: merge the required VTK core kits into `vtkCardioFlow.dll`.

## Verified VS2010 x64 + Qt4 Build

Verified tools:

- CMake: `C:\Program1\cmake-3.12.4-win64-x64`
- Qt4: `C:\Qt\4.8.5.64`
- Compiler: Visual Studio 2010 x64

Configure:

```bat
"C:\Program1\cmake-3.12.4-win64-x64\bin\cmake.exe" ^
  -S VTK5.10.1 ^
  -B build-cardioflow-vtk-core-dll-vs2010-qt4 ^
  -G "Visual Studio 10 2010 Win64" ^
  -DCMAKE_INSTALL_PREFIX="%CD%\bin-cardioflow-vtk-core-dll-vs2010-qt4" ^
  -DCMAKE_CONFIGURATION_TYPES=Release ^
  -DVTK_USE_QT=ON ^
  -DVTK_USE_QT5=OFF ^
  -DQT_QMAKE_EXECUTABLE="C:\Qt\4.8.5.64\bin\qmake.exe" ^
  -DVTK_CARDIOFLOW_CORE_DLL=ON ^
  -DVTK_USE_VOLUMERENDERING=OFF ^
  -DVTK_BUILD_QT_DESIGNER_PLUGIN=OFF
```

Build:

```bat
"C:\Program1\cmake-3.12.4-win64-x64\bin\cmake.exe" ^
  --build build-cardioflow-vtk-core-dll-vs2010-qt4 ^
  --config Release ^
  -- /m:8
```

Install:

```bat
"C:\Program1\cmake-3.12.4-win64-x64\bin\cmake.exe" ^
  --build build-cardioflow-vtk-core-dll-vs2010-qt4 ^
  --config Release ^
  --target INSTALL
```

Installed runtime VTK DLLs:

```text
bin-cardioflow-vtk-core-dll-vs2010-qt4/bin/
  QVTK.dll
  vtkCardioFlow.dll
```

`dumpbin /DEPENDENTS` confirms that `QVTK.dll` depends on `vtkCardioFlow.dll`, and `vtkCardioFlow.dll` does not depend on split VTK kit DLLs such as `vtkCommon.dll` or `vtkRendering.dll`.

Qt4 runtime DLLs, such as `QtCore4.dll`, `QtGui4.dll`, and `QtSql4.dll`, must be available through `PATH` or copied next to the executable.

## Notes

- Build and install directories are local generated files and should not be committed.
- VS2010 x64 + Qt4 has been build-verified.
- The Qt5 path remains supported through `VTK_USE_QT5=ON`.
