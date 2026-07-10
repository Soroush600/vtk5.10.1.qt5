#pragma once

#include "vtkPolyData.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkPolyDataMapper
{
public:
  vtkPolyDataMapper() : Input(0) {}

  void SetInputData(vtkPolyData* input) { this->Input = input; }
  vtkPolyData* GetInput() const { return this->Input; }

  void Render()
  {
#ifdef _WIN32
    if (!this->Input)
    {
      return;
    }
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      for (int j = 0; j < 3; ++j)
      {
        const vtkVec3 p = this->Input->GetPoint(tri[static_cast<size_t>(j)]);
        const vtkVec3 n = vtkNormalize(p);
        glNormal3d(n.x, n.y, n.z);
        glVertex3d(p.x, p.y, p.z);
      }
    }
    glEnd();
#endif
  }

private:
  vtkPolyData* Input;
};

