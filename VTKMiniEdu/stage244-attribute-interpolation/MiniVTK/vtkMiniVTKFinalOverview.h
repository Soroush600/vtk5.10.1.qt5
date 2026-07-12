#ifndef vtkMiniVTKFinalOverview_h
#define vtkMiniVTKFinalOverview_h

#include <sstream>
#include <string>
#include <vector>

class vtkMiniVTKFinalOverview
{
public:
  vtkMiniVTKFinalOverview()
    : MainGoal("用足够精简的源码重建原生 VTK 独立 3D 窗口、交互、pipeline 和 OpenGL 封装学习框架")
  {
    this->Volumes.push_back(Volume("基础 3D 窗口与 OpenGL 封装", "stage01-stage60",
      "从 Win32 OpenGL 窗口、Renderer、Actor、Mapper 到基础数据对象。"));
    this->Volumes.push_back(Volume("数据模型、pipeline 与交互扩展", "stage61-stage120",
      "把数据流、request、交互器、widget 和选择机制组织成可读小系统。"));
    this->Volumes.push_back(Volume("高级渲染、调试和应用框架", "stage121-stage180",
      "补充渲染资源、pass、应用外壳、调试视图和轻量工具。"));
    this->Volumes.push_back(Volume("源码阅读闭环", "stage181-stage200",
      "用测试、源码地图、阅读指南和架构总览把 MiniVTK 与 VTK 5.10.1 对齐。"));

    this->FutureDirections.push_back("继续阅读 VTK 5.10.1 Rendering 源码");
    this->FutureDirections.push_back("对照 MiniVTK 扩展现代 OpenGL backend");
    this->FutureDirections.push_back("把 pipeline/request 机制拆成更细专题");
    this->FutureDirections.push_back("补充真实文件格式和测试基准");
  }

  int GetCompletedStageCount() const
  {
    return 200;
  }

  const char* GetMainGoal() const
  {
    return this->MainGoal.c_str();
  }

  int GetNumberOfVolumes() const
  {
    return static_cast<int>(this->Volumes.size());
  }

  const char* GetVolumeTitle(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfVolumes())
    {
      return "";
    }
    return this->Volumes[static_cast<size_t>(index)].Title.c_str();
  }

  const char* GetVolumeStageRange(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfVolumes())
    {
      return "";
    }
    return this->Volumes[static_cast<size_t>(index)].StageRange.c_str();
  }

  const char* GetVolumeSummary(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfVolumes())
    {
      return "";
    }
    return this->Volumes[static_cast<size_t>(index)].Summary.c_str();
  }

  int GetNumberOfFutureDirections() const
  {
    return static_cast<int>(this->FutureDirections.size());
  }

  const char* GetFutureDirection(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfFutureDirections())
    {
      return "";
    }
    return this->FutureDirections[static_cast<size_t>(index)].c_str();
  }

  std::string BuildSummary() const
  {
    std::ostringstream os;
    os << "MiniVTK final overview: " << this->GetCompletedStageCount() << " stages\n";
    os << "目标: " << this->MainGoal << "\n";
    for (size_t i = 0; i < this->Volumes.size(); ++i)
    {
      os << (i + 1) << ". " << this->Volumes[i].Title
         << " (" << this->Volumes[i].StageRange << ") - "
         << this->Volumes[i].Summary << "\n";
    }
    os << "后续专题:\n";
    for (size_t i = 0; i < this->FutureDirections.size(); ++i)
    {
      os << "- " << this->FutureDirections[i] << "\n";
    }
    return os.str();
  }

private:
  struct Volume
  {
    Volume(const char* title, const char* stageRange, const char* summary)
      : Title(title)
      , StageRange(stageRange)
      , Summary(summary)
    {
    }

    std::string Title;
    std::string StageRange;
    std::string Summary;
  };

  std::string MainGoal;
  std::vector<Volume> Volumes;
  std::vector<std::string> FutureDirections;
};

#endif
