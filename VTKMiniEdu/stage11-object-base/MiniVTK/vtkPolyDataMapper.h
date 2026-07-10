#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkPolyDataAlgorithm.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkPolyDataMapper
{
public:
  vtkPolyDataMapper() : Input(0), InputConnection(0) {}

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
    this->InputConnection = 0;
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    this->InputConnection = input;
    this->Input = 0;
  }

  vtkPolyData* GetInput() const { return this->Input; }

  void Update()
  {
    if (this->InputConnection && this->InputConnection->GetProducer())
    {
      this->InputConnection->GetProducer()->Update();
      this->Input = this->InputConnection->GetProducer()->GetOutput();
    }
  }

  void Render(vtkProperty* property)
  {
#ifdef _WIN32
    this->Update();
    if (!this->Input)
    {
      return;
    }

    if (property)
    {
      const vtkVec3 color = property->GetColor();
      glColor3d(color.x, color.y, color.z);
      glLineWidth(static_cast<GLfloat>(property->GetLineWidth()));
      glPointSize(static_cast<GLfloat>(property->GetPointSize()));
      if (property->GetRepresentation() == vtkProperty::Wireframe)
      {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      }
      else if (property->GetRepresentation() == vtkProperty::Points)
      {
        glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
      }
      else
      {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
      }
    }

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
#endif
  }

private:
  vtkPolyData* Input;
  vtkAlgorithmOutput* InputConnection;
};
