#ifndef vtkObserverEventPropagationCaseStudy_h
#define vtkObserverEventPropagationCaseStudy_h

#include <sstream>
#include <string>
#include <vector>

class vtkObserverEventPropagationCaseStudy
{
public:
  vtkObserverEventPropagationCaseStudy()
    : StageNumber(302)
    , Title("ObserverEventPropagationCaseStudy")
    , Category("真实源码对照案例")
    , Description("围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。")
  {
    this->StudyPoints.push_back("从 MiniVTK 的可运行对象出发，观察一个 VTK 子系统行为。");
    this->StudyPoints.push_back("把本阶段现象和 VTK 5.10.1 的真实源码入口建立联系。");
    this->StudyPoints.push_back("用 Demo 输出摘要，用 Tests 固化阶段主题和边界。");
    this->StudyPoints.push_back("保留后续扩展空间，让教学骨架可以逐步加深为真实实现。");
  }

  int GetStageNumber() const { return this->StageNumber; }
  const char* GetTitle() const { return this->Title.c_str(); }
  const char* GetCategory() const { return this->Category.c_str(); }
  const char* GetDescription() const { return this->Description.c_str(); }

  int GetNumberOfStudyPoints() const
  {
    return static_cast<int>(this->StudyPoints.size());
  }

  const char* GetStudyPoint(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfStudyPoints())
    {
      return "";
    }
    return this->StudyPoints[static_cast<size_t>(index)].c_str();
  }

  bool IsStage(int number) const
  {
    return this->StageNumber == number;
  }

  std::string BuildSummary() const
  {
    std::ostringstream os;
    os << "Stage " << this->StageNumber << ": " << this->Title << "\n";
    os << "Category: " << this->Category << "\n";
    os << "Description: " << this->Description << "\n";
    for (size_t i = 0; i < this->StudyPoints.size(); ++i)
    {
      os << "Study " << (i + 1) << ": " << this->StudyPoints[i] << "\n";
    }
    return os.str();
  }

private:
  int StageNumber;
  std::string Title;
  std::string Category;
  std::string Description;
  std::vector<std::string> StudyPoints;
};

#endif