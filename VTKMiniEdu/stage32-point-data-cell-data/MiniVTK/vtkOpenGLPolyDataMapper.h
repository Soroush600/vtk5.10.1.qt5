#pragma once

#include "vtkCamera.h"
#include "vtkLight.h"
#include "vtkOpenGLBufferObject.h"
#include "vtkOpenGLState.h"
#include "vtkOpenGLVertexArrayObject.h"
#include "vtkPolyDataMapper.h"
#include "vtkShaderProgram.h"

#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkOpenGLPolyDataMapper : public vtkPolyDataMapper
{
public:
  vtkOpenGLPolyDataMapper()
    : Light(0),
      Camera(0),
      BufferBuildTime(0),
      LastInputBuildMTime(0),
      DrawCallCount(0),
      LastDrawVertexCount(0)
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkOpenGLPolyDataMapper") ||
      this->vtkPolyDataMapper::IsA(typeName);
  }

  void Render(vtkProperty* property)
  {
    this->Update();
    if (!this->Input)
    {
      return;
    }

    this->PrepareModernResources(property);

#ifdef _WIN32
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      for (int j = 0; j < 3; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(tri[static_cast<size_t>(j)]);
        vtkVec3 n = vtkNormalize(p);
        if (this->Input->GetNumberOfPointNormals() == this->Input->GetNumberOfPoints())
        {
          n = this->Input->GetPointNormal(tri[static_cast<size_t>(j)]);
        }
        glNormal3d(n.x, n.y, n.z);
        glVertex3d(p.x, p.y, p.z);
      }
    }
    glEnd();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
#else
    (void)property;
#endif
  }

  vtkOpenGLState* GetState() { return &this->State; }
  vtkOpenGLBufferObject* GetVertexBuffer() { return &this->VertexBuffer; }
  vtkOpenGLBufferObject* GetNormalBuffer() { return &this->NormalBuffer; }
  vtkOpenGLVertexArrayObject* GetVertexArrayObject() { return &this->VertexArrayObject; }
  int GetDrawCallCount() const { return this->DrawCallCount; }
  int GetLastDrawVertexCount() const { return this->LastDrawVertexCount; }
  unsigned long GetBufferBuildTime() const { return this->BufferBuildTime; }
  void SetLight(vtkLight* light) { this->Light = light; }
  void SetCamera(vtkCamera* camera) { this->Camera = camera; }

  void PrepareModernResources(vtkProperty* property)
  {
    this->State.ApplyProperty(property);
    this->BuildBufferObjects();
    this->BindVertexArray();
    if (property)
    {
      const vtkVec3 color = property->GetColor();
      this->Shader.SetUniform("diffuseColor", color.x, color.y, color.z);
    }
    this->ApplyLightingUniforms();
    this->ApplyCameraUniforms();
    this->LastDrawVertexCount = this->VertexBuffer.GetNumberOfTuples();
    ++this->DrawCallCount;
  }

  void BuildBufferObjects()
  {
    this->Update();
    if (!this->Input)
    {
      this->VertexBuffer.Release();
      this->NormalBuffer.Release();
      this->BufferBuildTime = 0;
      this->LastInputBuildMTime = 0;
      return;
    }
    if (this->LastInputBuildMTime == this->Input->GetMTime())
    {
      return;
    }

    std::vector<double> vertices;
    std::vector<double> normals;
    vertices.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 9));
    normals.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 9));
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      for (int j = 0; j < 3; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(tri[static_cast<size_t>(j)]);
        vertices.push_back(p.x);
        vertices.push_back(p.y);
        vertices.push_back(p.z);
        vtkVec3 n = vtkNormalize(p);
        if (this->Input->GetNumberOfPointNormals() == this->Input->GetNumberOfPoints())
        {
          n = this->Input->GetPointNormal(tri[static_cast<size_t>(j)]);
        }
        normals.push_back(n.x);
        normals.push_back(n.y);
        normals.push_back(n.z);
      }
    }

    if (vertices.empty())
    {
      this->VertexBuffer.Release();
      this->NormalBuffer.Release();
      this->BufferBuildTime = this->Input->GetMTime();
      this->LastInputBuildMTime = this->Input->GetMTime();
      return;
    }
    this->VertexBuffer.Upload(&vertices[0], static_cast<int>(vertices.size() / 3), 3);
    this->NormalBuffer.Upload(&normals[0], static_cast<int>(normals.size() / 3), 3);
    this->BufferBuildTime = this->NextResourceTime();
    this->LastInputBuildMTime = this->Input->GetMTime();
  }

  void BindVertexArray()
  {
    this->BuildBufferObjects();
    this->BuildShaderProgram();
    this->VertexArrayObject.Bind();
    this->VertexArrayObject.AddAttributeArray("vertexMC", &this->VertexBuffer, 3);
    this->VertexArrayObject.AddAttributeArray("normalMC", &this->NormalBuffer, 3);
    this->Shader.GetAttributeLocation("vertexMC");
    this->Shader.GetAttributeLocation("normalMC");
  }

  vtkShaderProgram* GetShaderProgram() { return &this->Shader; }

  void BuildShaderProgram()
  {
    if (this->Shader.GetLinked())
    {
      return;
    }
    this->Shader.SetVertexShaderSource(
      "attribute vec3 vertexMC;\n"
      "attribute vec3 normalMC;\n"
      "uniform mat4 modelViewProjectionMatrix;\n"
      "void main()\n"
      "{\n"
      "  gl_Position = modelViewProjectionMatrix * vec4(vertexMC, 1.0);\n"
      "}\n");
    this->Shader.SetFragmentShaderSource(
      "uniform vec3 diffuseColor;\n"
      "uniform vec3 lightDirection;\n"
      "uniform vec3 lightColor;\n"
      "void main()\n"
      "{\n"
      "  gl_FragColor = vec4(diffuseColor, 1.0);\n"
      "}\n");
    this->Shader.CompileAndLink();
    this->Shader.GetAttributeLocation("vertexMC");
    this->Shader.GetAttributeLocation("normalMC");
  }

private:
  void ApplyLightingUniforms()
  {
    vtkVec3 direction = vtkMakeVec3(0.0, 0.0, 1.0);
    vtkVec3 color = vtkMakeVec3(1.0, 1.0, 1.0);
    if (this->Light)
    {
      direction = vtkNormalize(this->Light->GetPosition());
      color = vtkScale(this->Light->GetColor(), this->Light->GetIntensity());
    }
    this->Shader.SetUniform("lightDirection", direction.x, direction.y, direction.z);
    this->Shader.SetUniform("lightColor", color.x, color.y, color.z);
  }

  void ApplyCameraUniforms()
  {
    if (this->Camera)
    {
      this->Shader.SetMatrixUniform("modelViewProjectionMatrix",
        this->Camera->GetCompositeProjectionMatrix(1.0));
      return;
    }
    this->Shader.SetMatrixUniform("modelViewProjectionMatrix", vtkMatrix4x4());
  }

  vtkLight* Light;
  vtkCamera* Camera;
  vtkOpenGLState State;
  vtkOpenGLBufferObject VertexBuffer;
  vtkOpenGLBufferObject NormalBuffer;
  vtkOpenGLVertexArrayObject VertexArrayObject;
  vtkShaderProgram Shader;
  unsigned long BufferBuildTime;
  unsigned long LastInputBuildMTime;
  int DrawCallCount;
  int LastDrawVertexCount;

  static unsigned long NextResourceTime()
  {
    static unsigned long resourceTime = 100000;
    return ++resourceTime;
  }
};
