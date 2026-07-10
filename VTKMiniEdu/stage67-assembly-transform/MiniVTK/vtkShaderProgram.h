#pragma once

#include "vtkMatrix4x4.h"
#include "vtkTypes.h"

#include <map>
#include <string>

class vtkShaderProgram
{
public:
  vtkShaderProgram()
    : Linked(false)
  {
  }

  void SetVertexShaderSource(const char* source)
  {
    this->VertexShaderSource = source ? source : "";
    this->Linked = false;
  }

  void SetFragmentShaderSource(const char* source)
  {
    this->FragmentShaderSource = source ? source : "";
    this->Linked = false;
  }

  const std::string& GetVertexShaderSource() const { return this->VertexShaderSource; }
  const std::string& GetFragmentShaderSource() const { return this->FragmentShaderSource; }

  bool CompileAndLink()
  {
    this->Linked = !this->VertexShaderSource.empty() && !this->FragmentShaderSource.empty();
    return this->Linked;
  }

  bool GetLinked() const { return this->Linked; }

  int GetAttributeLocation(const char* name)
  {
    if (!name)
    {
      return -1;
    }
    const std::string key(name);
    std::map<std::string, int>::const_iterator found = this->AttributeLocations.find(key);
    if (found != this->AttributeLocations.end())
    {
      return found->second;
    }
    const int location = static_cast<int>(this->AttributeLocations.size());
    this->AttributeLocations[key] = location;
    return location;
  }

  void SetUniform(const char* name, double x, double y, double z)
  {
    if (!name)
    {
      return;
    }
    this->Uniforms[name] = vtkMakeVec3(x, y, z);
  }

  bool HasUniform(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    return this->Uniforms.find(name) != this->Uniforms.end();
  }

  vtkVec3 GetUniform(const char* name) const
  {
    if (!name)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    std::map<std::string, vtkVec3>::const_iterator found = this->Uniforms.find(name);
    if (found == this->Uniforms.end())
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return found->second;
  }

  void SetMatrixUniform(const char* name, const vtkMatrix4x4& matrix)
  {
    if (!name)
    {
      return;
    }
    this->MatrixUniforms[name] = matrix;
  }

  bool HasMatrixUniform(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    return this->MatrixUniforms.find(name) != this->MatrixUniforms.end();
  }

  vtkMatrix4x4 GetMatrixUniform(const char* name) const
  {
    if (!name)
    {
      return vtkMatrix4x4();
    }
    std::map<std::string, vtkMatrix4x4>::const_iterator found = this->MatrixUniforms.find(name);
    if (found == this->MatrixUniforms.end())
    {
      return vtkMatrix4x4();
    }
    return found->second;
  }

private:
  std::string VertexShaderSource;
  std::string FragmentShaderSource;
  bool Linked;
  std::map<std::string, int> AttributeLocations;
  std::map<std::string, vtkVec3> Uniforms;
  std::map<std::string, vtkMatrix4x4> MatrixUniforms;
};
