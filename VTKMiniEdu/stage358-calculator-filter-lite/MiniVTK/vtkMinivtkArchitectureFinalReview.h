#ifndef vtkMinivtkArchitectureFinalReview_h
#define vtkMinivtkArchitectureFinalReview_h

#include <sstream>
#include <string>
#include <vector>

class vtkMinivtkArchitectureFinalReview
{
public:
  vtkMinivtkArchitectureFinalReview()
    : StageNumber(299)
    , Title("MinivtkArchitectureFinalReview")
    , Category("教学工具和课程化收束")
    , Description("最终架构复盘，按对象、数据、pipeline、rendering、interaction 五层总结。")
  {
    this->Methods.push_back("保持 MiniVTK 阶段独立目录，便于和上一阶段做源码 diff。");
    this->Methods.push_back("只新增当前主题所需的最小教学对象，不追求完整 VTK 兼容。");
    this->Methods.push_back("Demo 输出阶段摘要，Tests 固化类名、主题和设计边界。");
    this->Methods.push_back("后续可继续把该类扩展为更接近真实 VTK 的实现。");
  }

  int GetStageNumber() const { return this->StageNumber; }
  const char* GetTitle() const { return this->Title.c_str(); }
  const char* GetCategory() const { return this->Category.c_str(); }
  const char* GetDescription() const { return this->Description.c_str(); }

  int GetNumberOfMethods() const
  {
    return static_cast<int>(this->Methods.size());
  }

  const char* GetMethod(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfMethods())
    {
      return "";
    }
    return this->Methods[static_cast<size_t>(index)].c_str();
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
    for (size_t i = 0; i < this->Methods.size(); ++i)
    {
      os << "Method " << (i + 1) << ": " << this->Methods[i] << "\n";
    }
    return os.str();
  }

private:
  int StageNumber;
  std::string Title;
  std::string Category;
  std::string Description;
  std::vector<std::string> Methods;
};

#endif