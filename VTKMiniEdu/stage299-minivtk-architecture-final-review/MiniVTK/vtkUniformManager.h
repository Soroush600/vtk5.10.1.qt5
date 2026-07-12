#pragma once

#include "vtkMatrix4x4.h"
#include "vtkShaderProgram.h"
#include "vtkTypes.h"

#include <map>
#include <string>

class vtkUniformManager
{
public:
  vtkUniformManager()
  {
  }

  void SetUniform1f(const char* name, double x)
  {
    this->SetUniform3f(name, x, 0.0, 0.0);
  }

  void SetUniform3f(const char* name, double x, double y, double z)
  {
    if (!name)
    {
      return;
    }
    this->VectorUniforms[name] = vtkMakeVec3(x, y, z);
  }

  void SetMatrix4x4(const char* name, const vtkMatrix4x4& matrix)
  {
    if (!name)
    {
      return;
    }
    this->MatrixUniforms[name] = matrix;
  }

  bool HasUniform(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    const std::string key(name);
    return this->VectorUniforms.find(key) != this->VectorUniforms.end() ||
      this->MatrixUniforms.find(key) != this->MatrixUniforms.end();
  }

  int GetNumberOfUniforms() const
  {
    return static_cast<int>(this->VectorUniforms.size() + this->MatrixUniforms.size());
  }

  void Clear()
  {
    this->VectorUniforms.clear();
    this->MatrixUniforms.clear();
  }

  void ApplyToShader(vtkShaderProgram* shader) const
  {
    if (!shader)
    {
      return;
    }
    for (std::map<std::string, vtkVec3>::const_iterator it = this->VectorUniforms.begin();
      it != this->VectorUniforms.end(); ++it)
    {
      shader->SetUniform(it->first.c_str(), it->second.x, it->second.y, it->second.z);
    }
    for (std::map<std::string, vtkMatrix4x4>::const_iterator it = this->MatrixUniforms.begin();
      it != this->MatrixUniforms.end(); ++it)
    {
      shader->SetMatrixUniform(it->first.c_str(), it->second);
    }
  }

private:
  std::map<std::string, vtkVec3> VectorUniforms;
  std::map<std::string, vtkMatrix4x4> MatrixUniforms;
};
