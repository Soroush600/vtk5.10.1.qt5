#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkSourceMap
{
public:
  struct Entry
  {
    Entry(const char* className, const char* module, const char* headerPath,
      const char* implementationPath, const char* role)
      : ClassName(className),
        Module(module),
        HeaderPath(headerPath),
        ImplementationPath(implementationPath),
        Role(role)
    {
    }

    std::string ClassName;
    std::string Module;
    std::string HeaderPath;
    std::string ImplementationPath;
    std::string Role;
  };

  vtkSourceMap()
  {
    this->Add("vtkObjectBase", "Common", "Common/vtkObjectBase.h",
      "Common/vtkObjectBase.cxx", "引用计数和对象生命周期根类");
    this->Add("vtkObject", "Common", "Common/vtkObject.h",
      "Common/vtkObject.cxx", "事件、observer 和调试能力的基础类");
    this->Add("vtkAlgorithm", "Filtering", "Filtering/vtkAlgorithm.h",
      "Filtering/vtkAlgorithm.cxx", "pipeline 算法执行入口");
    this->Add("vtkPolyData", "Filtering", "Filtering/vtkPolyData.h",
      "Filtering/vtkPolyData.cxx", "多边形数据对象和拓扑结构");
    this->Add("vtkRenderer", "Rendering", "Rendering/vtkRenderer.h",
      "Rendering/vtkRenderer.cxx", "场景管理、相机、灯光和 prop 渲染调度");
    this->Add("vtkRenderWindow", "Rendering", "Rendering/vtkRenderWindow.h",
      "Rendering/vtkRenderWindow.cxx", "窗口、OpenGL 上下文和渲染循环入口");
    this->Add("vtkActor", "Rendering", "Rendering/vtkActor.h",
      "Rendering/vtkActor.cxx", "连接 mapper、property 和空间变换的可渲染对象");
    this->Add("vtkPolyDataMapper", "Rendering", "Rendering/vtkPolyDataMapper.h",
      "Rendering/vtkPolyDataMapper.cxx", "把 vtkPolyData 转换为渲染所需数据");
    this->Add("vtkOpenGLPolyDataMapper", "Rendering",
      "Rendering/vtkOpenGLPolyDataMapper.h",
      "Rendering/vtkOpenGLPolyDataMapper.cxx", "OpenGL mapper，封装 VBO、shader 和 draw call");
    this->Add("vtkWin32OpenGLRenderWindow", "Rendering",
      "Rendering/vtkWin32OpenGLRenderWindow.h",
      "Rendering/vtkWin32OpenGLRenderWindow.cxx", "Win32 原生窗口和 OpenGL context 创建");
  }

  int GetNumberOfEntries() const
  {
    return static_cast<int>(this->Entries.size());
  }

  bool HasClass(const char* className) const
  {
    return this->Find(className) != 0;
  }

  const char* GetModule(const char* className) const
  {
    const Entry* entry = this->Find(className);
    return entry ? entry->Module.c_str() : "";
  }

  const char* GetHeaderPath(const char* className) const
  {
    const Entry* entry = this->Find(className);
    return entry ? entry->HeaderPath.c_str() : "";
  }

  const char* GetImplementationPath(const char* className) const
  {
    const Entry* entry = this->Find(className);
    return entry ? entry->ImplementationPath.c_str() : "";
  }

  const char* GetRole(const char* className) const
  {
    const Entry* entry = this->Find(className);
    return entry ? entry->Role.c_str() : "";
  }

  int GetNumberOfEntriesInModule(const char* module) const
  {
    const std::string name = module ? module : "";
    int count = 0;
    for (size_t i = 0; i < this->Entries.size(); ++i)
    {
      if (this->Entries[i].Module == name)
      {
        ++count;
      }
    }
    return count;
  }

  std::string BuildModuleSummary(const char* module) const
  {
    const std::string name = module ? module : "";
    std::ostringstream text;
    for (size_t i = 0; i < this->Entries.size(); ++i)
    {
      if (this->Entries[i].Module == name)
      {
        text << this->Entries[i].ClassName << " -> "
             << this->Entries[i].ImplementationPath << "\n";
      }
    }
    return text.str();
  }

private:
  void Add(const char* className, const char* module, const char* headerPath,
    const char* implementationPath, const char* role)
  {
    this->Entries.push_back(Entry(className, module, headerPath, implementationPath, role));
  }

  const Entry* Find(const char* className) const
  {
    const std::string name = className ? className : "";
    for (size_t i = 0; i < this->Entries.size(); ++i)
    {
      if (this->Entries[i].ClassName == name)
      {
        return &this->Entries[i];
      }
    }
    return 0;
  }

  std::vector<Entry> Entries;
};
