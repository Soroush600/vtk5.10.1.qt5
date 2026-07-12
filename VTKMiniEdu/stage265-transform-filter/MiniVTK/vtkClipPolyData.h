#pragma once

#include "vtkImplicitFunction.h"
#include "vtkPlane.h"
#include "vtkPolyDataAlgorithm.h"

class vtkClipPolyData : public vtkPolyDataAlgorithm
{
public:
  vtkClipPolyData()
    : Input(0),
      ClipFunction(&this->Plane)
  {
  }

  void SetInputData(vtkPolyData* input)
  {
    if (this->Input != input)
    {
      this->Input = input;
      this->Modified();
    }
  }

  void SetPlane(double ox, double oy, double oz, double nx, double ny, double nz)
  {
    this->Plane.SetOrigin(ox, oy, oz);
    this->Plane.SetNormal(nx, ny, nz);
    this->ClipFunction = &this->Plane;
    this->Modified();
  }

  void SetClipFunction(vtkImplicitFunction* function)
  {
    this->ClipFunction = function ? function : &this->Plane;
    this->Modified();
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (!this->Input)
    {
      return;
    }

    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = this->Input->GetPoint(i);
      this->Output.AddPoint(point.x, point.y, point.z);
    }

    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = this->Input->GetTriangle(i);
      if (this->EvaluatePoint(triangle[0]) >= 0.0 &&
          this->EvaluatePoint(triangle[1]) >= 0.0 &&
          this->EvaluatePoint(triangle[2]) >= 0.0)
      {
        this->Output.AddTriangle(triangle[0], triangle[1], triangle[2]);
      }
    }
  }

  unsigned long GetInputMTime() const
  {
    return this->Input ? this->Input->GetMTime() : 0;
  }

private:
  double EvaluatePoint(int pointId) const
  {
    return this->ClipFunction ?
      this->ClipFunction->EvaluateFunction(this->Input->GetPoint(pointId)) : 0.0;
  }

  vtkPolyData* Input;
  vtkPlane Plane;
  vtkImplicitFunction* ClipFunction;
};
