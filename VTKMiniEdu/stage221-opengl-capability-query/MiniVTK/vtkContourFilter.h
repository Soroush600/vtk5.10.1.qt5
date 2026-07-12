#pragma once

#include "vtkFloatArray.h"
#include "vtkPolyDataAlgorithm.h"

#include <vector>

class vtkContourFilter : public vtkPolyDataAlgorithm
{
public:
  vtkContourFilter()
    : Input(0),
      Value(0.0)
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

  void SetValue(double value)
  {
    this->Value = value;
    this->Modified();
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (!this->Input || !this->Input->GetPointData()->GetScalars())
    {
      return;
    }

    vtkDataArray* scalars = this->Input->GetPointData()->GetScalars();
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = this->Input->GetTriangle(i);
      std::vector<int> contourPointIds;
      this->AddEdgeCrossing(triangle[0], triangle[1], scalars, contourPointIds);
      this->AddEdgeCrossing(triangle[1], triangle[2], scalars, contourPointIds);
      this->AddEdgeCrossing(triangle[2], triangle[0], scalars, contourPointIds);
      if (contourPointIds.size() == 2)
      {
        this->Output.AddLine(contourPointIds[0], contourPointIds[1]);
      }
    }
  }

  unsigned long GetInputMTime() const
  {
    return this->Input ? this->Input->GetMTime() : 0;
  }

private:
  void AddEdgeCrossing(int a, int b, vtkDataArray* scalars, std::vector<int>& contourPointIds)
  {
    const double sa = scalars->GetComponent(a, 0);
    const double sb = scalars->GetComponent(b, 0);
    if ((this->Value < sa && this->Value < sb) ||
        (this->Value > sa && this->Value > sb) ||
        sa == sb)
    {
      return;
    }

    const double t = (this->Value - sa) / (sb - sa);
    if (t < 0.0 || t > 1.0)
    {
      return;
    }

    const vtkVec3 pa = this->Input->GetPoint(a);
    const vtkVec3 pb = this->Input->GetPoint(b);
    const vtkVec3 point = vtkAdd(pa, vtkScale(vtkSubtract(pb, pa), t));
    contourPointIds.push_back(this->Output.AddPoint(point.x, point.y, point.z));
  }

  vtkPolyData* Input;
  double Value;
};
