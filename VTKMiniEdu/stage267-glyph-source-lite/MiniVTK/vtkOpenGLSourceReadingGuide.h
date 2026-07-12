#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkOpenGLSourceReadingGuide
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

  vtkOpenGLSourceReadingGuide()
  {
    this->Add("窗口和 OpenGL context", "vtkWin32OpenGLRenderWindow",
      "Rendering/vtkWin32OpenGLRenderWindow.cxx",
      "先读 Win32 窗口创建、像素格式选择和 OpenGL context 创建。");
    this->Add("渲染窗口入口", "vtkRenderWindow",
      "Rendering/vtkRenderWindow.cxx",
      "理解 Render() 如何进入 renderer 列表和平台窗口实现。");
    this->Add("OpenGL mapper", "vtkOpenGLPolyDataMapper",
      "Rendering/vtkOpenGLPolyDataMapper.cxx",
      "跟踪 polydata 如何转换为 OpenGL buffer、attribute 和 draw call。");
    this->Add("shader 和 uniform", "vtkOpenGLPolyDataMapper",
      "Rendering/vtkOpenGLPolyDataMapper.cxx",
      "重点寻找 shader 源码构造、uniform 设置和矩阵传递。");
    this->Add("draw call 发出点", "vtkOpenGLPolyDataMapper",
      "Rendering/vtkOpenGLPolyDataMapper.cxx",
      "定位 glDrawElements 或等价 draw call 的调用位置。");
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
