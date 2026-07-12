#pragma once

#include "vtkCamera.h"
#include "vtkDataArray.h"
#include "vtkLight.h"
#include "vtkLookupTable.h"
#include "vtkOpenGLBufferObject.h"
#include "vtkOpenGLErrorChecker.h"
#include "vtkOpenGLState.h"
#include "vtkOpenGLVertexArrayObject.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderTimer.h"
#include "vtkShaderProgram.h"
#include "vtkTextureObject.h"
#include "vtkUniformManager.h"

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
      LookupTable(0),
      Texture(0),
      BufferBuildTime(0),
      LastInputBuildMTime(0),
      DrawCallCount(0),
      LastDrawVertexCount(0),
      LastDrawLineVertexCount(0),
      LastDrawPointVertexCount(0),
      ResourceReleaseCount(0)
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
    for (int i = 0; i < this->Input->GetNumberOfPolygons(); ++i)
    {
      vtkCellArray* polygons = this->Input->GetPolygons();
      const int count = polygons->GetNumberOfIds(i);
      for (int j = 1; j < count - 1; ++j)
      {
        const int tri[3] = {
          polygons->GetId(i, 0),
          polygons->GetId(i, j),
          polygons->GetId(i, j + 1)
        };
        for (int k = 0; k < 3; ++k)
        {
          const vtkVec3 p = this->Input->GetPoint(tri[k]);
          vtkVec3 n = vtkNormalize(p);
          if (this->Input->GetNumberOfPointNormals() == this->Input->GetNumberOfPoints())
          {
            n = this->Input->GetPointNormal(tri[k]);
          }
          glNormal3d(n.x, n.y, n.z);
          glVertex3d(p.x, p.y, p.z);
        }
      }
    }
    glEnd();
    glBegin(GL_LINES);
    for (int i = 0; i < this->Input->GetNumberOfLines(); ++i)
    {
      const std::array<int, 2>& line = this->Input->GetLine(i);
      for (int j = 0; j < 2; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(line[static_cast<size_t>(j)]);
        glVertex3d(p.x, p.y, p.z);
      }
    }
    for (int i = 0; i < this->Input->GetNumberOfPolylines(); ++i)
    {
      vtkCellArray* polylines = this->Input->GetPolylines();
      const int count = polylines->GetNumberOfIds(i);
      for (int j = 0; j < count - 1; ++j)
      {
        const vtkVec3 p0 = this->Input->GetPoint(polylines->GetId(i, j));
        const vtkVec3 p1 = this->Input->GetPoint(polylines->GetId(i, j + 1));
        glVertex3d(p0.x, p0.y, p0.z);
        glVertex3d(p1.x, p1.y, p1.z);
      }
    }
    glEnd();
    glBegin(GL_POINTS);
    for (int i = 0; i < this->Input->GetNumberOfVertices(); ++i)
    {
      const vtkVec3 p = this->Input->GetPoint(this->Input->GetVertex(i));
      glVertex3d(p.x, p.y, p.z);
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
  vtkOpenGLBufferObject* GetColorBuffer() { return &this->ColorBuffer; }
  vtkOpenGLBufferObject* GetTexCoordBuffer() { return &this->TexCoordBuffer; }
  vtkOpenGLBufferObject* GetLineVertexBuffer() { return &this->LineVertexBuffer; }
  vtkOpenGLBufferObject* GetPointVertexBuffer() { return &this->PointVertexBuffer; }
  vtkOpenGLVertexArrayObject* GetVertexArrayObject() { return &this->VertexArrayObject; }
  int GetDrawCallCount() const { return this->DrawCallCount; }
  int GetLastDrawVertexCount() const { return this->LastDrawVertexCount; }
  int GetLastDrawLineVertexCount() const { return this->LastDrawLineVertexCount; }
  int GetLastDrawPointVertexCount() const { return this->LastDrawPointVertexCount; }
  int GetNumberOfMappedVertexIds() const { return static_cast<int>(this->MappedPointIds.size()); }
  int GetInputPointIdForVertex(int vertexId) const
  {
    if (vertexId < 0 || vertexId >= static_cast<int>(this->MappedPointIds.size()))
    {
      return -1;
    }
    return this->MappedPointIds[static_cast<size_t>(vertexId)];
  }
  int GetInputCellIdForVertex(int vertexId) const
  {
    if (vertexId < 0 || vertexId >= static_cast<int>(this->MappedCellIds.size()))
    {
      return -1;
    }
    return this->MappedCellIds[static_cast<size_t>(vertexId)];
  }
  unsigned long GetBufferBuildTime() const { return this->BufferBuildTime; }
  vtkRenderTimer* GetRenderTimer() { return &this->Timer; }
  vtkOpenGLErrorChecker* GetOpenGLErrorChecker() { return &this->ErrorChecker; }
  void SetLight(vtkLight* light) { this->Light = light; }
  void SetCamera(vtkCamera* camera) { this->Camera = camera; }
  void SetLookupTable(vtkLookupTable* table) { this->LookupTable = table; }
  vtkLookupTable* GetLookupTable() const { return this->LookupTable; }
  void SetTexture(vtkTextureObject* texture)
  {
    if (this->Texture == texture)
    {
      return;
    }
    this->Texture = texture;
    this->LastInputBuildMTime = 0;
  }
  vtkTextureObject* GetTexture() const { return this->Texture; }

  void SetInputData(vtkPolyData* input)
  {
    if (this->GetInput() && this->GetInput() != input)
    {
      this->ReleaseGraphicsResources();
    }
    this->vtkPolyDataMapper::SetInputData(input);
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    if (this->GetInputConnection() && this->GetInputConnection() != input)
    {
      this->ReleaseGraphicsResources();
    }
    this->vtkPolyDataMapper::SetInputConnection(input);
  }

  void ReleaseGraphicsResources()
  {
    this->VertexBuffer.Release();
    this->NormalBuffer.Release();
    this->ColorBuffer.Release();
    this->TexCoordBuffer.Release();
    this->LineVertexBuffer.Release();
    this->PointVertexBuffer.Release();
    this->VertexArrayObject.Release();
    this->MappedPointIds.clear();
    this->MappedCellIds.clear();
    this->BufferBuildTime = 0;
    this->LastInputBuildMTime = 0;
    this->LastDrawVertexCount = 0;
    this->LastDrawLineVertexCount = 0;
    this->LastDrawPointVertexCount = 0;
    ++this->ResourceReleaseCount;
  }

  int GetResourceReleaseCount() const { return this->ResourceReleaseCount; }

  void PrepareModernResources(vtkProperty* property)
  {
    this->ErrorChecker.CheckNoError("PrepareModernResources.begin");
    this->State.ApplyProperty(property);
    this->BuildBufferObjects();
    this->BindVertexArray();
    this->Uniforms.Clear();
    if (property)
    {
      const vtkVec3 color = property->GetColor();
      this->Uniforms.SetUniform3f("diffuseColor", color.x, color.y, color.z);
    }
    this->ApplyLightingUniforms();
    this->ApplyCameraUniforms();
    this->Uniforms.SetUniform1f("textureEnabled",
      (this->Texture && this->TexCoordBuffer.GetNumberOfTuples() > 0) ? 1.0 : 0.0);
    this->Uniforms.ApplyToShader(&this->Shader);
    this->ErrorChecker.CheckNoError("PrepareModernResources.end");
    this->LastDrawVertexCount = this->VertexBuffer.GetNumberOfTuples();
    this->LastDrawLineVertexCount = this->LineVertexBuffer.GetNumberOfTuples();
    this->LastDrawPointVertexCount = this->PointVertexBuffer.GetNumberOfTuples();
    ++this->DrawCallCount;
  }

  void BuildBufferObjects()
  {
    this->Timer.StartMapperUpload();
    this->Update();
    if (!this->Input)
    {
      this->VertexBuffer.Release();
      this->NormalBuffer.Release();
      this->ColorBuffer.Release();
      this->TexCoordBuffer.Release();
      this->LineVertexBuffer.Release();
      this->PointVertexBuffer.Release();
      this->MappedPointIds.clear();
      this->MappedCellIds.clear();
      this->LastDrawVertexCount = 0;
      this->LastDrawLineVertexCount = 0;
      this->LastDrawPointVertexCount = 0;
      this->BufferBuildTime = 0;
      this->LastInputBuildMTime = 0;
      this->Timer.EndMapperUpload();
      return;
    }
    if (this->LastInputBuildMTime == this->Input->GetMTime())
    {
      this->Timer.EndMapperUpload();
      return;
    }

    std::vector<double> vertices;
    std::vector<double> normals;
    std::vector<double> colors;
    std::vector<double> tcoords;
    std::vector<double> lineVertices;
    std::vector<double> pointVertices;
    this->MappedPointIds.clear();
    this->MappedCellIds.clear();
    vertices.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 9));
    normals.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 9));
    colors.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 9));
    tcoords.reserve(static_cast<size_t>(this->Input->GetNumberOfTriangles() * 6));
    lineVertices.reserve(static_cast<size_t>(this->Input->GetNumberOfLines() * 6));
    pointVertices.reserve(static_cast<size_t>(this->Input->GetNumberOfVertices() * 3));
    vtkDataArray* scalars = this->Input->GetPointData()->GetScalars();
    vtkDataArray* pointTCoords = this->Input->GetPointData()->GetTCoords();
    const bool useTCoords = this->Texture && pointTCoords &&
      pointTCoords->GetNumberOfComponents() >= 2 &&
      pointTCoords->GetNumberOfTuples() >= this->Input->GetNumberOfPoints();
    vtkDataArray* cellScalars = this->Input->GetCellData()->GetScalars();
    double scalarRange[2] = { 0.0, 1.0 };
    const bool useScalars = this->ComputeScalarRange(scalars, scalarRange);
    const bool useCellScalars = !useScalars && this->ComputeCellScalarRange(cellScalars, scalarRange);
    vtkLookupTable defaultLookupTable;
    defaultLookupTable.SetTableRange(scalarRange[0], scalarRange[1]);
    vtkLookupTable* activeLookupTable = this->LookupTable ? this->LookupTable : &defaultLookupTable;
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      for (int j = 0; j < 3; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(tri[static_cast<size_t>(j)]);
        this->AppendMappedIds(tri[static_cast<size_t>(j)], i);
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
        if (useScalars)
        {
          this->AppendScalarColor(
            scalars->GetComponent(tri[static_cast<size_t>(j)], 0),
            activeLookupTable,
            colors);
        }
        else if (useCellScalars)
        {
          this->AppendScalarColor(cellScalars->GetComponent(i, 0), activeLookupTable, colors);
        }
        if (useTCoords)
        {
          tcoords.push_back(pointTCoords->GetComponent(tri[static_cast<size_t>(j)], 0));
          tcoords.push_back(pointTCoords->GetComponent(tri[static_cast<size_t>(j)], 1));
        }
      }
    }
    for (int i = 0; i < this->Input->GetNumberOfPolygons(); ++i)
    {
      vtkCellArray* polygons = this->Input->GetPolygons();
      const int count = polygons->GetNumberOfIds(i);
      for (int j = 1; j < count - 1; ++j)
      {
        this->AppendTriangleVertex(polygons->GetId(i, 0), useScalars, scalars, activeLookupTable,
          vertices, normals, colors, useTCoords, pointTCoords, tcoords);
        this->AppendTriangleVertex(polygons->GetId(i, j), useScalars, scalars, activeLookupTable,
          vertices, normals, colors, useTCoords, pointTCoords, tcoords);
        this->AppendTriangleVertex(polygons->GetId(i, j + 1), useScalars, scalars, activeLookupTable,
          vertices, normals, colors, useTCoords, pointTCoords, tcoords);
      }
    }
    for (int i = 0; i < this->Input->GetNumberOfLines(); ++i)
    {
      const std::array<int, 2>& line = this->Input->GetLine(i);
      for (int j = 0; j < 2; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(line[static_cast<size_t>(j)]);
        lineVertices.push_back(p.x);
        lineVertices.push_back(p.y);
        lineVertices.push_back(p.z);
      }
    }
    for (int i = 0; i < this->Input->GetNumberOfPolylines(); ++i)
    {
      vtkCellArray* polylines = this->Input->GetPolylines();
      const int count = polylines->GetNumberOfIds(i);
      for (int j = 0; j < count - 1; ++j)
      {
        const vtkVec3 p0 = this->Input->GetPoint(polylines->GetId(i, j));
        const vtkVec3 p1 = this->Input->GetPoint(polylines->GetId(i, j + 1));
        lineVertices.push_back(p0.x);
        lineVertices.push_back(p0.y);
        lineVertices.push_back(p0.z);
        lineVertices.push_back(p1.x);
        lineVertices.push_back(p1.y);
        lineVertices.push_back(p1.z);
      }
    }
    for (int i = 0; i < this->Input->GetNumberOfVertices(); ++i)
    {
      const vtkVec3 p = this->Input->GetPoint(this->Input->GetVertex(i));
      pointVertices.push_back(p.x);
      pointVertices.push_back(p.y);
      pointVertices.push_back(p.z);
    }

    if (vertices.empty() && lineVertices.empty() && pointVertices.empty())
    {
      this->VertexBuffer.Release();
      this->NormalBuffer.Release();
      this->ColorBuffer.Release();
      this->LineVertexBuffer.Release();
      this->PointVertexBuffer.Release();
      this->MappedPointIds.clear();
      this->MappedCellIds.clear();
      this->LastDrawVertexCount = 0;
      this->LastDrawLineVertexCount = 0;
      this->LastDrawPointVertexCount = 0;
      this->BufferBuildTime = this->Input->GetMTime();
      this->LastInputBuildMTime = this->Input->GetMTime();
      this->Timer.EndMapperUpload();
      return;
    }
    if (!vertices.empty())
    {
      this->VertexBuffer.Upload(&vertices[0], static_cast<int>(vertices.size() / 3), 3);
      this->NormalBuffer.Upload(&normals[0], static_cast<int>(normals.size() / 3), 3);
    }
    else
    {
      this->VertexBuffer.Release();
      this->NormalBuffer.Release();
    }
    if ((useScalars || useCellScalars) && !colors.empty())
    {
      this->ColorBuffer.Upload(&colors[0], static_cast<int>(colors.size() / 3), 3);
    }
    else
    {
      this->ColorBuffer.Release();
    }
    if (useTCoords && !tcoords.empty())
    {
      this->TexCoordBuffer.Upload(&tcoords[0], static_cast<int>(tcoords.size() / 2), 2);
    }
    else
    {
      this->TexCoordBuffer.Release();
    }
    if (!lineVertices.empty())
    {
      this->LineVertexBuffer.Upload(&lineVertices[0], static_cast<int>(lineVertices.size() / 3), 3);
    }
    else
    {
      this->LineVertexBuffer.Release();
    }
    if (!pointVertices.empty())
    {
      this->PointVertexBuffer.Upload(&pointVertices[0], static_cast<int>(pointVertices.size() / 3), 3);
    }
    else
    {
      this->PointVertexBuffer.Release();
    }
    this->LastDrawVertexCount = this->VertexBuffer.GetNumberOfTuples();
    this->LastDrawLineVertexCount = this->LineVertexBuffer.GetNumberOfTuples();
    this->LastDrawPointVertexCount = this->PointVertexBuffer.GetNumberOfTuples();
    this->BufferBuildTime = this->NextResourceTime();
    this->LastInputBuildMTime = this->Input->GetMTime();
    this->Timer.EndMapperUpload();
  }

  void BindVertexArray()
  {
    this->BuildBufferObjects();
    this->BuildShaderProgram();
    this->VertexArrayObject.Bind();
    this->VertexArrayObject.AddAttributeArray("vertexMC", &this->VertexBuffer, 3);
    this->VertexArrayObject.AddAttributeArray("normalMC", &this->NormalBuffer, 3);
    if (this->ColorBuffer.GetNumberOfTuples() > 0)
    {
      this->VertexArrayObject.AddAttributeArray("scalarColor", &this->ColorBuffer, 3);
    }
    if (this->TexCoordBuffer.GetNumberOfTuples() > 0)
    {
      this->VertexArrayObject.AddAttributeArray("tcoordMC", &this->TexCoordBuffer, 2);
    }
    this->Shader.GetAttributeLocation("vertexMC");
    this->Shader.GetAttributeLocation("normalMC");
    this->Shader.GetAttributeLocation("scalarColor");
    this->Shader.GetAttributeLocation("tcoordMC");
    this->Uniforms.SetUniform1f("textureEnabled",
      (this->Texture && this->TexCoordBuffer.GetNumberOfTuples() > 0) ? 1.0 : 0.0);
    this->Uniforms.ApplyToShader(&this->Shader);
  }

  vtkShaderProgram* GetShaderProgram() { return &this->Shader; }
  vtkUniformManager* GetUniformManager() { return &this->Uniforms; }

  void AddVertexShaderReplacement(const char* originalValue,
    const char* replacementValue,
    bool replaceAll)
  {
    this->Shader.AddShaderReplacement(vtkShaderProgram::Vertex,
      originalValue, replacementValue, replaceAll);
  }

  void AddFragmentShaderReplacement(const char* originalValue,
    const char* replacementValue,
    bool replaceAll)
  {
    this->Shader.AddShaderReplacement(vtkShaderProgram::Fragment,
      originalValue, replacementValue, replaceAll);
  }

  void BuildShaderProgram()
  {
    if (this->Shader.GetLinked())
    {
      return;
    }
    this->Shader.SetVertexShaderSource(
      "attribute vec3 vertexMC;\n"
      "attribute vec3 normalMC;\n"
      "attribute vec3 scalarColor;\n"
      "attribute vec2 tcoordMC;\n"
      "uniform mat4 modelViewProjectionMatrix;\n"
      "void main()\n"
      "{\n"
      "  gl_Position = modelViewProjectionMatrix * vec4(vertexMC, 1.0);\n"
      "  //VTK::Position::Impl\n"
      "}\n");
    this->Shader.SetFragmentShaderSource(
      "uniform vec3 diffuseColor;\n"
      "uniform vec3 lightDirection;\n"
      "uniform vec3 lightColor;\n"
      "uniform vec3 textureEnabled;\n"
      "void main()\n"
      "{\n"
      "  //VTK::Color::Impl\n"
      "  gl_FragColor = vec4(diffuseColor, 1.0);\n"
      "}\n");
    this->Shader.CompileAndLink();
    this->Shader.GetAttributeLocation("vertexMC");
    this->Shader.GetAttributeLocation("normalMC");
    this->Shader.GetAttributeLocation("scalarColor");
    this->Shader.GetAttributeLocation("tcoordMC");
  }

private:
  void AppendMappedIds(int pointId, int cellId)
  {
    this->MappedPointIds.push_back(pointId);
    this->MappedCellIds.push_back(cellId);
  }

  void AppendTriangleVertex(
    int pointId,
    bool useScalars,
    vtkDataArray* scalars,
    vtkLookupTable* activeLookupTable,
    std::vector<double>& vertices,
    std::vector<double>& normals,
    std::vector<double>& colors,
    bool useTCoords,
    vtkDataArray* pointTCoords,
    std::vector<double>& tcoords)
  {
    const vtkVec3 p = this->Input->GetPoint(pointId);
    this->AppendMappedIds(pointId, -1);
    vertices.push_back(p.x);
    vertices.push_back(p.y);
    vertices.push_back(p.z);
    vtkVec3 n = vtkNormalize(p);
    if (this->Input->GetNumberOfPointNormals() == this->Input->GetNumberOfPoints())
    {
      n = this->Input->GetPointNormal(pointId);
    }
    normals.push_back(n.x);
    normals.push_back(n.y);
    normals.push_back(n.z);
    if (useScalars)
    {
      this->AppendScalarColor(scalars->GetComponent(pointId, 0), activeLookupTable, colors);
    }
    if (useTCoords)
    {
      tcoords.push_back(pointTCoords->GetComponent(pointId, 0));
      tcoords.push_back(pointTCoords->GetComponent(pointId, 1));
    }
  }

  bool ComputeScalarRange(vtkDataArray* scalars, double range[2]) const
  {
    if (!scalars || scalars->GetNumberOfTuples() < this->Input->GetNumberOfPoints())
    {
      return false;
    }
    double minimum = scalars->GetComponent(0, 0);
    double maximum = minimum;
    for (int i = 1; i < scalars->GetNumberOfTuples(); ++i)
    {
      const double value = scalars->GetComponent(i, 0);
      if (value < minimum)
      {
        minimum = value;
      }
      if (value > maximum)
      {
        maximum = value;
      }
    }
    range[0] = minimum;
    range[1] = maximum;
    return true;
  }

  bool ComputeCellScalarRange(vtkDataArray* scalars, double range[2]) const
  {
    if (!scalars || scalars->GetNumberOfTuples() < this->Input->GetNumberOfCells())
    {
      return false;
    }
    double minimum = scalars->GetComponent(0, 0);
    double maximum = minimum;
    for (int i = 1; i < scalars->GetNumberOfTuples(); ++i)
    {
      const double value = scalars->GetComponent(i, 0);
      if (value < minimum)
      {
        minimum = value;
      }
      if (value > maximum)
      {
        maximum = value;
      }
    }
    range[0] = minimum;
    range[1] = maximum;
    return true;
  }

  void AppendScalarColor(double value, vtkLookupTable* lookupTable, std::vector<double>& colors) const
  {
    const vtkVec3 color = lookupTable->MapValue(value);
    colors.push_back(color.x);
    colors.push_back(color.y);
    colors.push_back(color.z);
  }

  void ApplyLightingUniforms()
  {
    vtkVec3 direction = vtkMakeVec3(0.0, 0.0, 1.0);
    vtkVec3 color = vtkMakeVec3(1.0, 1.0, 1.0);
    if (this->Light)
    {
      direction = vtkNormalize(this->Light->GetPosition());
      color = vtkScale(this->Light->GetColor(), this->Light->GetIntensity());
    }
    this->Uniforms.SetUniform3f("lightDirection", direction.x, direction.y, direction.z);
    this->Uniforms.SetUniform3f("lightColor", color.x, color.y, color.z);
  }

  void ApplyCameraUniforms()
  {
    if (this->Camera)
    {
      this->Uniforms.SetMatrix4x4("modelViewProjectionMatrix",
        this->Camera->GetCompositeProjectionMatrix(1.0));
      return;
    }
    this->Uniforms.SetMatrix4x4("modelViewProjectionMatrix", vtkMatrix4x4());
  }

  vtkLight* Light;
  vtkCamera* Camera;
  vtkLookupTable* LookupTable;
  vtkTextureObject* Texture;
  vtkOpenGLState State;
  vtkOpenGLBufferObject VertexBuffer;
  vtkOpenGLBufferObject NormalBuffer;
  vtkOpenGLBufferObject ColorBuffer;
  vtkOpenGLBufferObject TexCoordBuffer;
  vtkOpenGLBufferObject LineVertexBuffer;
  vtkOpenGLBufferObject PointVertexBuffer;
  vtkOpenGLVertexArrayObject VertexArrayObject;
  vtkShaderProgram Shader;
  vtkUniformManager Uniforms;
  vtkOpenGLErrorChecker ErrorChecker;
  vtkRenderTimer Timer;
  unsigned long BufferBuildTime;
  unsigned long LastInputBuildMTime;
  int DrawCallCount;
  int LastDrawVertexCount;
  int LastDrawLineVertexCount;
  int LastDrawPointVertexCount;
  int ResourceReleaseCount;
  std::vector<int> MappedPointIds;
  std::vector<int> MappedCellIds;

  static unsigned long NextResourceTime()
  {
    static unsigned long resourceTime = 100000;
    return ++resourceTime;
  }
};
