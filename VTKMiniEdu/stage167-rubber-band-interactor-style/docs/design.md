# Stage 167 设计说明：Rubber Band Interactor Style

## 目标

Stage 167 加入橡皮筋框选交互风格：

```text
vtkInteractorStyleRubberBandPick
```

它把鼠标按下、移动、释放转换为一个 `vtkAreaPicker` 屏幕矩形区域。

## 为什么这样设计

前面已经有：

```text
vtkAreaPicker          保存屏幕矩形框选区域
vtkSelection           表达选择结果
```

现在需要把用户输入事件接到框选逻辑上。Stage 167 不直接绑定 Win32 消息，而是先做一个可测试的 interactor style：它只接受抽象的鼠标事件方法，并在释放鼠标时生成 area picker 矩形。

## 新增类

新增：

```text
vtkInteractorStyleRubberBandPick
```

核心接口：

```text
OnLeftButtonDown(x, y)
OnMouseMove(x, y)
OnLeftButtonUp(x, y)
GetIsDragging()
GetCurrentX()
GetCurrentY()
GetAreaPicker()
```

## 这样做的好处

- 把“交互事件”和“框选区域”连接起来。
- 不依赖真实窗口消息，测试可以直接调用事件方法。
- 保留 interactor style 的职责边界：它解释输入事件，不直接修改 mapper。
- 后续可以接入 `vtkRenderWindowInteractor` 或 style 切换机制。

## 方法

状态机很小：

```text
LeftButtonDown  -> 记录起点，进入 dragging
MouseMove       -> 更新当前点
LeftButtonUp    -> 退出 dragging，生成 vtkAreaPicker 矩形
```

释放时会自动把起点和终点归一为左上角加正宽高。

## 测试覆盖

测试验证：

- style 默认不处于 dragging。
- 左键按下进入 dragging。
- 鼠标移动更新当前点。
- 左键释放退出 dragging。
- 释放后生成有效 area picker。
- 生成的矩形包含拖拽起点和终点。

## 和前面阶段的关系

Stage 161 加入 `vtkAreaPicker`。

Stage 167 加入使用 area picker 的交互风格。

后续 stage 会继续加入 actor 拖动 style 和运行时 style 切换。

学习路径是：

```text
先有框选数据结构
再让鼠标事件生成框选区域
最后把框选区域转换为 selection
```

## 本阶段边界

本阶段刻意不做：

- 不接 Win32 消息循环。
- 不绘制橡皮筋矩形 overlay。
- 不自动执行 pick。
- 不生成 `vtkSelection`。
- 不处理 Shift/Ctrl 等修饰键。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
