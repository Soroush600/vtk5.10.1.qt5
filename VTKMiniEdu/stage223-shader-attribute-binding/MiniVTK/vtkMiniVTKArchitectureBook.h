#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkMiniVTKArchitectureBook
{
public:
  struct Chapter
  {
    Chapter(const char* key, const char* title, const char* stageRange,
      const char* summary)
      : Key(key),
        Title(title),
        StageRange(stageRange),
        Summary(summary)
    {
    }

    std::string Key;
    std::string Title;
    std::string StageRange;
    std::string Summary;
  };

  vtkMiniVTKArchitectureBook()
  {
    this->Add("ObjectModel", "对象模型", "stage11-stage20",
      "vtkObjectBase、vtkObject、引用计数、observer 和 command 构成 MiniVTK 的对象根基。");
    this->Add("DataModel", "数据模型", "stage31-stage60",
      "vtkPolyData、数组、属性数据和多种 dataset 组织几何与字段。");
    this->Add("Pipeline", "Pipeline", "stage61-stage89",
      "Algorithm、Executive、Request 和 Information 组成下游拉动上游的更新模型。");
    this->Add("Rendering", "Rendering", "stage01-stage30",
      "Renderer、RenderWindow、Actor、Mapper 和 Camera 组成基础 3D 显示路径。");
    this->Add("OpenGL", "OpenGL 封装", "stage21-stage30",
      "OpenGL state、buffer、VAO、shader 和 mapper 展示 VTK 对底层图形 API 的封装。");
    this->Add("Interaction", "交互与 Widget", "stage41-stage57",
      "InteractorStyle、picker、widget 和 annotation 表达原生 3D 窗口交互。");
    this->Add("Testing", "测试与调试", "stage185-stage194",
      "资源报告、场景检查、图像回归、golden data 和性能计数构成调试闭环。");
    this->Add("SourceReading", "源码阅读", "stage195-stage198",
      "SourceMap 和三类 reading guide 把 MiniVTK 映射回 VTK 5.10.1 源码。");
  }

  int GetNumberOfChapters() const
  {
    return static_cast<int>(this->Chapters.size());
  }

  const char* GetChapterTitle(int index) const
  {
    const Chapter* chapter = this->GetChapter(index);
    return chapter ? chapter->Title.c_str() : "";
  }

  bool HasChapter(const char* title) const
  {
    return this->FindByTitle(title) != 0 || this->FindByKey(title) != 0;
  }

  const char* GetStageRange(const char* keyOrTitle) const
  {
    const Chapter* chapter = this->Find(keyOrTitle);
    return chapter ? chapter->StageRange.c_str() : "";
  }

  const char* GetChapterSummary(const char* keyOrTitle) const
  {
    const Chapter* chapter = this->Find(keyOrTitle);
    return chapter ? chapter->Summary.c_str() : "";
  }

  std::string BuildTableOfContents() const
  {
    std::ostringstream text;
    for (size_t i = 0; i < this->Chapters.size(); ++i)
    {
      text << (i + 1) << ". " << this->Chapters[i].Title
           << " (" << this->Chapters[i].StageRange << ")"
           << " - " << this->Chapters[i].Summary << "\n";
    }
    return text.str();
  }

private:
  void Add(const char* key, const char* title, const char* stageRange,
    const char* summary)
  {
    this->Chapters.push_back(Chapter(key, title, stageRange, summary));
  }

  const Chapter* GetChapter(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Chapters.size()))
    {
      return 0;
    }
    return &this->Chapters[static_cast<size_t>(index)];
  }

  const Chapter* Find(const char* keyOrTitle) const
  {
    const Chapter* byKey = this->FindByKey(keyOrTitle);
    return byKey ? byKey : this->FindByTitle(keyOrTitle);
  }

  const Chapter* FindByKey(const char* key) const
  {
    const std::string value = key ? key : "";
    for (size_t i = 0; i < this->Chapters.size(); ++i)
    {
      if (this->Chapters[i].Key == value)
      {
        return &this->Chapters[i];
      }
    }
    return 0;
  }

  const Chapter* FindByTitle(const char* title) const
  {
    const std::string value = title ? title : "";
    for (size_t i = 0; i < this->Chapters.size(); ++i)
    {
      if (this->Chapters[i].Title == value)
      {
        return &this->Chapters[i];
      }
    }
    return 0;
  }

  std::vector<Chapter> Chapters;
};
