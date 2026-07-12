#ifndef vtkObjectSourceReading_h
#define vtkObjectSourceReading_h

#include <sstream>
#include <string>
#include <vector>

class vtkObjectSourceReading
{
public:
  vtkObjectSourceReading()
    : Topic("vtkObject 源码阅读对照")
    , VTKClass("vtkObject")
    , SourcePath("Common/vtkObject.cxx")
    , Goal("理解 VTK 对象如何承载 ModifiedTime、Observer、DebugName 和对象创建语义。")
  {
    this->Steps.push_back("从 Demo 或测试中的 MiniVTK 类名出发。");
    this->Steps.push_back("在 VTK 5.10.1 中定位同名类或同职责类的头文件。");
    this->Steps.push_back("先读 public API，再读核心执行函数，不从宏和平台分支开始。");
    this->Steps.push_back("对照阅读 vtkObject、vtkObjectBase、vtkTypeMacro 和对象创建路径。");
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