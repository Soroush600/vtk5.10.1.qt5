# VTK 5.10.1 Qt4/Qt5 兼容版

本仓库基于 VTK 5.10.1 源码做了 Qt 兼容和 CardioFlow 精简构建适配，目标是同时支持：

- Qt5.15.2 + MinGW 8.1 64-bit
- Qt4.8.5 + Visual Studio 2010 x64
- QVTK 嵌入 Qt 窗口交互显示
- CardioFlow 使用场景下尽量减少运行时 VTK DLL 数量

当前源码已支持通过 `VTK_USE_QT5` 在 Qt4 / Qt5 之间切换。

## 目录说明

- `VTK5.10.1/`：修改后的 VTK 5.10.1 源码
- `build-cardioflow-vtk-core-dll-vs2010-qt4/`：VS2010 x64 + Qt4 构建目录，本地生成，不建议提交
- `bin-cardioflow-vtk-core-dll-vs2010-qt4/`：VS2010 x64 + Qt4 安装目录，本地生成，不建议提交
- `build-cardioflow-vtk-core-dll/`：MinGW/Qt5 CardioFlow core DLL 构建目录，本地生成，不建议提交
- `bin-cardioflow-vtk-core-dll/`：MinGW/Qt5 CardioFlow core DLL 安装目录，本地生成，不建议提交

## 主要改动

### Qt4 / Qt5 双兼容

新增 CMake 选项：

```cmake
VTK_USE_QT5
```

- `VTK_USE_QT5=ON`：使用 Qt5，默认路径
- `VTK_USE_QT5=OFF`：使用 Qt4

Qt5 使用 `find_package(Qt5 ...)` 和 `qt5_wrap_cpp`。

Qt4 使用 `find_package(Qt4 ...)`、`${QT_USE_FILE}` 和 `QT4_WRAP_CPP`。

`QVTKWidget.h` 已按 Qt 版本切换头文件：

- Qt5：`<QtWidgets/QWidget>`
- Qt4：`<QWidget>`

### CardioFlow core DLL

新增/使用：

```cmake
VTK_CARDIOFLOW_CORE_DLL=ON
```

该模式下会把 CardioFlow 所需的 VTK core kit 合并为一个运行时 DLL：

- `vtkCardioFlow.dll`

同时保留 Qt 嵌入窗口库：

- `QVTK.dll`

VS2010 不支持 MinGW 的 `--whole-archive` 链接方式，因此 MSVC 路径下改为直接把相关 kit 源文件编译进 `vtkCardioFlow.dll`。

### 精简策略

- 图像 IO 保留 PNG 相关能力
- 关闭未使用的 Chart 相关构建
- CardioFlow core DLL 模式下关闭 VolumeRendering
- 优先减少 DLL 个数，而不是优先减少总体体积

## VS2010 x64 + Qt4 构建

已验证环境：

- CMake：`C:\Program1\cmake-3.12.4-win64-x64`
- Qt4：`C:\Qt\4.8.5.64`
- 编译器：Visual Studio 2010 x64

配置命令示例：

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

编译：

```bat
"C:\Program1\cmake-3.12.4-win64-x64\bin\cmake.exe" ^
  --build build-cardioflow-vtk-core-dll-vs2010-qt4 ^
  --config Release ^
  -- /m:8
```

安装：

```bat
"C:\Program1\cmake-3.12.4-win64-x64\bin\cmake.exe" ^
  --build build-cardioflow-vtk-core-dll-vs2010-qt4 ^
  --config Release ^
  --target INSTALL
```

已验证安装目录：

```text
bin-cardioflow-vtk-core-dll-vs2010-qt4/
  bin/
    QVTK.dll
    vtkCardioFlow.dll
  include/vtk-5.10/
  lib/vtk-5.10/
```

当前 Release 构建结果：

- `QVTK.dll`：约 0.27 MB
- `vtkCardioFlow.dll`：约 19.74 MB

`dumpbin /DEPENDENTS` 验证结果：

- `QVTK.dll` 依赖 `vtkCardioFlow.dll`
- `vtkCardioFlow.dll` 不依赖 `vtkCommon.dll`、`vtkRendering.dll` 等拆分 VTK kit DLL

运行时还需要 Qt4 DLL 可被找到，例如：

- `QtCore4.dll`
- `QtGui4.dll`
- `QtSql4.dll`

可从 `C:\Qt\4.8.5.64\bin` 复制到程序目录，或加入 `PATH`。

## Qt5 / MinGW 构建

Qt5 默认启用：

```bat
-DVTK_USE_QT=ON ^
-DVTK_USE_QT5=ON ^
-DQt5_DIR="C:\Qt\5.15.2\mingw81_64\lib\cmake\Qt5"
```

如果继续使用 CardioFlow core DLL 合并模式：

```bat
-DVTK_CARDIOFLOW_CORE_DLL=ON
```

Qt5/MinGW 路径保留原来的 whole-archive 合并逻辑。

## 注意事项

- 构建目录和安装目录属于本地生成物，不建议提交到 git。
- VS2010 + Qt4 已实编验证通过。
- Qt5 路径保留兼容逻辑；如切换 Qt5 构建，建议重新执行完整 configure/build/install。
- 如果需要 Qt Designer 插件，可单独打开 `VTK_BUILD_QT_DESIGNER_PLUGIN`，当前 CardioFlow core DLL 包默认关闭该插件。
