#pragma once

#include <sstream>
#include <string>

class vtkModuleLayoutNotes
{
public:
  vtkModuleLayoutNotes()
  {
    this->Modules[0] = Module("CommonCore", "Common/Core", "对象模型、引用计数、observer、时间戳和基础工具。");
    this->Modules[1] = Module("CommonDataModel", "Common/DataModel", "数据对象、数据集、cell、数组属性和 bounds。");
    this->Modules[2] = Module("FiltersCore", "Filters/Core", "source、filter、pipeline request 和几何处理算法。");
    this->Modules[3] = Module("RenderingOpenGL", "Rendering/OpenGL", "OpenGL mapper、shader、buffer、texture、FBO 和 render pass。");
    this->Modules[4] = Module("IO", "IO", "reader、writer、scene loader 和文件格式入口。");
    this->Modules[5] = Module("Interaction", "Rendering/Core", "interactor、style、widget、picker 和 selection 交互层。");
  }

  int GetNumberOfModules() const
  {
    return 6;
  }

  const char* GetModuleName(int index) const
  {
    const Module* module = this->GetModule(index);
    return module ? module->Name.c_str() : "";
  }

  const char* GetVTKDirectory(int index) const
  {
    const Module* module = this->GetModule(index);
    return module ? module->Directory.c_str() : "";
  }

  std::string GetModuleRole(int index) const
  {
    const Module* module = this->GetModule(index);
    return module ? module->Role : "";
  }

  std::string BuildSummary() const
  {
    std::ostringstream summary;
    for (int i = 0; i < this->GetNumberOfModules(); ++i)
    {
      if (i > 0)
      {
        summary << "\n";
      }
      summary << this->Modules[i].Name << " -> " << this->Modules[i].Directory
              << ": " << this->Modules[i].Role;
    }
    return summary.str();
  }

private:
  struct Module
  {
    Module()
    {
    }

    Module(const char* name, const char* directory, const char* role)
      : Name(name),
        Directory(directory),
        Role(role)
    {
    }

    std::string Name;
    std::string Directory;
    std::string Role;
  };

  const Module* GetModule(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfModules())
    {
      return 0;
    }
    return &this->Modules[index];
  }

  Module Modules[6];
};
