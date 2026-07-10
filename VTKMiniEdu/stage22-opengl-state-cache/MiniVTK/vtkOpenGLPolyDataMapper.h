#pragma once

#include "vtkOpenGLState.h"
#include "vtkPolyDataMapper.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkOpenGLPolyDataMapper : public vtkPolyDataMapper
{
public:
  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkOpenGLPolyDataMapper") ||
      this->vtkPolyDataMapper::IsA(typeName);
  }

  void Render(vtkProperty* property)
  {
#ifdef _WIN32
    this->Update();
    if (!this->Input)
    {
      return;
    }

    this->State.ApplyProperty(property);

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
    vtkPolyDataMapper::Render(property);
#endif
  }

  vtkOpenGLState* GetState() { return &this->State; }

private:
  vtkOpenGLState State;
};
