#pragma once

#include "vtkFloatArray.h"
#include "vtkPolyDataAlgorithm.h"

class vtkElevationFilter : public vtkPolyDataAlgorithm
{
public:
  vtkElevationFilter()
    : Input(0),
      LowPoint(vtkMakeVec3(0.0, 0.0, 0.0)),
      HighPoint(vtkMakeVec3(0.0, 0.0, 1.0))
  {
    this->Scalars.SetName("Elevation");
    this->Scalars.SetNumberOfComponents(1);
  }

  void SetInputData(vtkPolyData* input)
  {
    if (this->Input != input)
    {
      this->Input = input;
      this->Modified();
    }
  }

  void SetLowPoint(double x, double y, double z)
  {
    this->LowPoint = vtkMakeVec3(x, y, z);
    this->Modified();
  }

  void SetHighPoint(double x, double y, double z)
  {
    this->HighPoint = vtkMakeVec3(x, y, z);
    this->Modified();
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    this->Scalars = vtkFloatArray();
    this->Scalars.SetName("Elevation");
    this->Scalars.SetNumberOfComponents(1);
    if (!this->Input)
    {
      return;
    }

    const vtkVec3 axis = vtkSubtract(this->HighPoint, this->LowPoint);
    double length2 = vtkDot(axis, axis);
    if (length2 <= 0.0)
    {
      length2 = 1.0;
    }

    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = this->Input->GetPoint(i);
      this->Output.AddPoint(point.x, point.y, point.z);
      double t = vtkDot(vtkSubtract(point, this->LowPoint), axis) / length2;
      if (t < 0.0) t = 0.0;
      if (t > 1.0) t = 1.0;
      this->Scalars.InsertNextValue(t);
    }
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = this->Input->GetTriangle(i);
      this->Output.AddTriangle(triangle[0], triangle[1], triangle[2]);
    }
    this->Output.GetPointData()->SetScalars(&this->Scalars);
  }

  unsigned long GetInputMTime() const
  {
    return this->Input ? this->Input->GetMTime() : 0;
  }

private:
  vtkPolyData* Input;
  vtkVec3 LowPoint;
  vtkVec3 HighPoint;
  vtkFloatArray Scalars;
};
