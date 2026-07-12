#ifndef vtkInteractorSourceReading_h
#define vtkInteractorSourceReading_h

#include <sstream>
#include <string>
#include <vector>

class vtkInteractorSourceReading
{
public:
  vtkInteractorSourceReading()
    : Topic("RenderWindowInteractor 源码阅读")
    , VTKClass("vtkRenderWindowInteractor")
    , SourcePath("Rendering/vtkRenderWindowInteractor.cxx")
    , Goal("理解平台消息如何变成 VTK 风格交互事件。")
  {
    this->Steps.push_back("从 Demo 或测试中的 MiniVTK 类名出发。");
    this->Steps.push_back("在 VTK 5.10.1 中定位同名类或同职责类的头文件。");
    this->Steps.push_back("先读 public API，再读核心执行函数，不从宏和平台分支开始。");
    this->Steps.push_back("对照阅读 vtkRenderWindowInteractor 的事件循环和平台事件转发。");
  }

  const char* GetTopic() const { return this->Topic.c_str(); }
  const char* GetVTKClass() const { return this->VTKClass.c_str(); }
  const char* GetSourcePath() const { return this->SourcePath.c_str(); }
  const char* GetGoal() const { return this->Goal.c_str(); }

  int GetNumberOfSteps() const
  {
    return static_cast<int>(this->Steps.size());
  }

  const char* GetStep(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfSteps())
    {
      return "";
    }
    return this->Steps[static_cast<size_t>(index)].c_str();
  }

  bool MentionsClass(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    return this->VTKClass == name || this->BuildSummary().find(name) != std::string::npos;
  }

  std::string BuildSummary() const
  {
    std::ostringstream os;
    os << this->Topic << "\n";
    os << "VTK class: " << this->VTKClass << "\n";
    os << "Source path: " << this->SourcePath << "\n";
    os << "Goal: " << this->Goal << "\n";
    for (size_t i = 0; i < this->Steps.size(); ++i)
    {
      os << "Step " << (i + 1) << ": " << this->Steps[i] << "\n";
    }
    return os.str();
  }

private:
  std::string Topic;
  std::string VTKClass;
  std::string SourcePath;
  std::string Goal;
  std::vector<std::string> Steps;
};

#endif