# Stage 14 设计说明：Command Observer

## 目标

Stage 14 在 Stage 13 的对象系统和 RenderWindow factory 基础上，引入极简事件观察者机制：

```text
vtkCommand
vtkCallbackCommand
AddObserver()
InvokeEvent()
```

本阶段支持两个核心事件：

```text
ModifiedEvent
RenderEvent
```

目标是理解 VTK 中“对象发出事件，外部命令响应事件”的基本思想。

## 为什么 VTK 需要这个概念

真实 VTK 中，很多行为不能靠直接函数调用硬编码。例如：

```text
对象被修改后通知外部
窗口渲染前后触发回调
鼠标键盘事件分发给交互器
UI 层监听 picker 结果
算法执行进度通知界面
```

如果每个对象都直接知道谁要响应它，依赖关系会变得很乱。

Observer 模式把关系改成：

```text
对象只负责 InvokeEvent
外部通过 AddObserver 注册回调
事件发生时统一调用 vtkCommand::Execute
```

## 主要变化

### `vtkCommand`

新增 `vtkCommand.h`。

它定义事件 ID：

```text
ModifiedEvent
RenderEvent
MouseMoveEvent
```

并提供虚函数：

```text
Execute(vtkObject* caller, unsigned long eventId, void* callData)
```

本阶段 `vtkCommand` 继承 `vtkObjectBase`，因此支持引用计数和 `Delete()`。它不继承 `vtkObject`，避免和 `vtkObject` 的 observer 列表形成头文件循环。

### `vtkCallbackCommand`

新增 `vtkCallbackCommand.h`。

它保存：

```text
Callback
ClientData
```

外部可以设置 C 风格回调函数：

```text
SetCallback()
SetClientData()
```

事件触发时调用：

```text
Callback(caller, eventId, clientData)
```

### `vtkObject`

新增 observer 列表：

```text
std::vector<ObserverEntry>
```

新增接口：

```text
AddObserver()
InvokeEvent()
```

`AddObserver()` 会对 command 调用 `Register()`，对象析构时会 `UnRegister()`，避免 command 在被观察期间提前释放。

`Modified()` 现在会：

```text
更新 MTime
InvokeEvent(ModifiedEvent)
```

### `vtkWin32OpenGLRenderWindow`

`Render()` 渲染完成后调用：

```text
InvokeEvent(RenderEvent)
```

这样外部可以监听窗口渲染事件。

## 这样设计的好处

- 对象和响应逻辑解耦。
- `Modified()` 不只是更新时间戳，也能通知外部。
- RenderWindow 可以发出渲染事件。
- 为后续鼠标事件、picker、UI 回调打基础。
- 保持接口接近 VTK：`AddObserver`、`InvokeEvent`、`vtkCommand::Execute`。

## 做了哪些简化

Stage 14 暂时不实现：

```text
observer tag
RemoveObserver
事件优先级
AbortFlag
复杂 callData 类型
vtkEventData
多个 command 子类
lambda/std::function 回调
线程安全
```

当前只支持：

```text
按 eventId 保存 observer
触发事件时顺序调用
CallbackCommand 计数/通知类回调
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage14.cpp
```

它验证：

```text
Modified() 会触发 ModifiedEvent
InvokeEvent(RenderEvent) 会触发 RenderEvent observer
```

再看：

```text
MiniVTK/vtkCommand.h
MiniVTK/vtkCallbackCommand.h
MiniVTK/vtkObject.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

最重要的调用链是：

```text
object->AddObserver(vtkCommand::ModifiedEvent, command)
object->Modified()
  -> vtkObject::InvokeEvent(ModifiedEvent)
  -> vtkCallbackCommand::Execute()
  -> 用户 callback
```

以及：

```text
window->Render()
  -> vtkWin32OpenGLRenderWindow::Render()
  -> InvokeEvent(RenderEvent)
```

