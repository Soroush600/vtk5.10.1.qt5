#pragma once

#include "vtkShaderProgram.h"

#include <map>
#include <sstream>
#include <string>

class vtkShaderCache
{
public:
  vtkShaderCache()
    : HitCount(0),
      MissCount(0)
  {
  }

  ~vtkShaderCache()
  {
    this->Clear();
  }

  vtkShaderProgram* GetOrCreateProgram(const char* vertexSource, const char* fragmentSource)
  {
    const std::string key = this->GetProgramKey(vertexSource, fragmentSource);
    std::map<std::string, vtkShaderProgram*>::iterator found = this->Programs.find(key);
    if (found != this->Programs.end())
    {
      ++this->HitCount;
      return found->second;
    }

    vtkShaderProgram* program = new vtkShaderProgram();
    program->SetVertexShaderSource(vertexSource);
    program->SetFragmentShaderSource(fragmentSource);
    program->CompileAndLink();
    this->Programs[key] = program;
    ++this->MissCount;
    return program;
  }

  std::string GetProgramKey(const char* vertexSource, const char* fragmentSource) const
  {
    const std::string vertex = vertexSource ? vertexSource : "";
    const std::string fragment = fragmentSource ? fragmentSource : "";
    std::ostringstream stream;
    stream << vertex.size() << ":" << vertex << "|" << fragment.size() << ":" << fragment;
    return stream.str();
  }

  int GetNumberOfPrograms() const
  {
    return static_cast<int>(this->Programs.size());
  }

  int GetHitCount() const { return this->HitCount; }
  int GetMissCount() const { return this->MissCount; }

  void Clear()
  {
    for (std::map<std::string, vtkShaderProgram*>::iterator it = this->Programs.begin();
      it != this->Programs.end(); ++it)
    {
      delete it->second;
    }
    this->Programs.clear();
  }

private:
  vtkShaderCache(const vtkShaderCache&);
  void operator=(const vtkShaderCache&);

  std::map<std::string, vtkShaderProgram*> Programs;
  int HitCount;
  int MissCount;
};
