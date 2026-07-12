#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkPipelineSourceReadingGuide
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

  vtkPipelineSourceReadingGuide()
  {
    this->Add("Algorithm 入口", "vtkAlgorithm",
      "Filtering/vtkAlgorithm.cxx",
      "先读 Update()、端口连接和 ProcessRequest 的入口关系。");
    this->Add("Executive 调度", "vtkExecutive",
      "Filtering/vtkExecutive.cxx",
      "理解 executive 如何组织 pipeline 更新顺序。");
    this->Add("Request 阶段", "vtkDemandDrivenPipeline",
      "Filtering/vtkDemandDrivenPipeline.cxx",
      "重点看 REQUEST_INFORMATION、REQUEST_UPDATE_EXTENT 和 REQUEST_DATA。");
    this->Add("Information 数据", "vtkInformation",
      "Common/vtkInformation.cxx",
      "理解 request 中的 key/value 如何传递更新范围和元数据。");
    this->Add("DataObject 输出", "vtkDataObject",
      "Filtering/vtkDataObject.cxx",
      "查看算法输出对象如何保存 pipeline 结果。");
    this->Add("mapper pull", "vtkPolyDataMapper",
      "Rendering/vtkPolyDataMapper.cxx",
      "从 mapper 输入端回看下游如何触发上游 Update。");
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
