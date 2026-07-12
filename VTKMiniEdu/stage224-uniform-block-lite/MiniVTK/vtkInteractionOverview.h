#pragma once

#include <sstream>
#include <string>

class vtkInteractionOverview
{
public:
  vtkInteractionOverview()
  {
    this->Layers[0] = Layer("RenderWindowInteractor", "接收平台窗口消息，并把鼠标键盘事件交给路由层。");
    this->Layers[1] = Layer("InteractorStyle", "把原始事件解释成相机旋转、平移、缩放或对象拖动。");
    this->Layers[2] = Layer("Widget", "优先处理特定交互工具的事件，例如框选、handle、plane 和测量。");
    this->Layers[3] = Layer("Representation", "保存 widget 的可见状态和屏幕/世界空间表现。");
    this->Layers[4] = Layer("Selection", "把拾取或框选结果整理成 actor、cell、point 的选择对象。");
  }

  int GetNumberOfLayers() const
  {
    return 5;
  }

  const char* GetLayerName(int index) const
  {
    const Layer* layer = this->GetLayer(index);
    return layer ? layer->Name.c_str() : "";
  }

  std::string GetLayerRole(int index) const
  {
    const Layer* layer = this->GetLayer(index);
    return layer ? layer->Role : "";
  }

  std::string BuildSummary() const
  {
    std::ostringstream summary;
    summary << "RenderWindowInteractor -> InteractorStyle -> Widget -> Representation -> Selection";
    for (int i = 0; i < this->GetNumberOfLayers(); ++i)
    {
      summary << "\n" << this->Layers[i].Name << ": " << this->Layers[i].Role;
    }
    return summary.str();
  }

private:
  struct Layer
  {
    Layer()
    {
    }

    Layer(const char* name, const char* role)
      : Name(name),
        Role(role)
    {
    }

    std::string Name;
    std::string Role;
  };

  const Layer* GetLayer(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfLayers())
    {
      return 0;
    }
    return &this->Layers[index];
  }

  Layer Layers[5];
};
