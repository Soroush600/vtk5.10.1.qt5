#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkObjectModelReadingGuide
{
public:
  struct Step
  {
    Step(const char* title, const char* className, const char* sourcePath,
      const char* goal)
      : Title(title),
        ClassName(className),
        SourcePath(sourcePath),
        Goal(goal)
    {
    }

    std::string Title;
    std::string ClassName;
    std::string SourcePath;
    std::string Goal;
  };

  vtkObjectModelReadingGuide()
  {
    this->Add("引用计数根类", "vtkObjectBase",
      "Common/vtkObjectBase.cxx",
      "先读 Register、UnRegister、Delete 和对象生命周期。");
    this->Add("事件和 observer", "vtkObject",
      "Common/vtkObject.cxx",
      "理解 Modified、InvokeEvent、AddObserver 和 observer 调度。");
    this->Add("factory 对象创建", "vtkObjectFactory",
      "Common/vtkObjectFactory.cxx",
      "查看 factory 如何替换 New() 创建路径和注册 override。");
    this->Add("命令基类", "vtkCommand",
      "Common/vtkCommand.cxx",
      "理解事件 id、Execute 接口和 observer command 的抽象边界。");
    this->Add("回调命令", "vtkCallbackCommand",
      "Common/vtkCallbackCommand.cxx",
      "跟踪 C 函数回调如何包装成 vtkCommand。");
  }

  int GetNumberOfSteps() const
  {
    return static_cast<int>(this->Steps.size());
  }

  const char* GetStepTitle(int index) const
  {
    const Step* step = this->GetStep(index);
    return step ? step->Title.c_str() : "";
  }

  const char* GetClassName(int index) const
  {
    const Step* step = this->GetStep(index);
    return step ? step->ClassName.c_str() : "";
  }

  const char* GetSourcePath(int index) const
  {
    const Step* step = this->GetStep(index);
    return step ? step->SourcePath.c_str() : "";
  }

  const char* GetReadingGoal(int index) const
  {
    const Step* step = this->GetStep(index);
    return step ? step->Goal.c_str() : "";
  }

  std::string BuildSummary() const
  {
    std::ostringstream text;
    for (size_t i = 0; i < this->Steps.size(); ++i)
    {
      text << (i + 1) << ". " << this->Steps[i].Title
           << " -> " << this->Steps[i].ClassName
           << " -> " << this->Steps[i].SourcePath
           << " : " << this->Steps[i].Goal << "\n";
    }
    return text.str();
  }

private:
  void Add(const char* title, const char* className, const char* sourcePath,
    const char* goal)
  {
    this->Steps.push_back(Step(title, className, sourcePath, goal));
  }

  const Step* GetStep(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Steps.size()))
    {
      return 0;
    }
    return &this->Steps[static_cast<size_t>(index)];
  }

  std::vector<Step> Steps;
};
