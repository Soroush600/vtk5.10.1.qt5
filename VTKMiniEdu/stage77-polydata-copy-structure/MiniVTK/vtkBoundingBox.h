#pragma once

#include "vtkTypes.h"

class vtkBoundingBox
{
public:
  vtkBoundingBox()
  {
    this->Reset();
  }

  void Reset()
  {
    this->Valid = false;
    this->Min = vtkMakeVec3(0.0, 0.0, 0.0);
    this->Max = vtkMakeVec3(0.0, 0.0, 0.0);
  }

  void AddPoint(vtkVec3 point)
  {
    if (!this->Valid)
    {
      this->Min = point;
      this->Max = point;
      this->Valid = true;
      return;
    }
    if (point.x < this->Min.x) this->Min.x = point.x;
    if (point.y < this->Min.y) this->Min.y = point.y;
    if (point.z < this->Min.z) this->Min.z = point.z;
    if (point.x > this->Max.x) this->Max.x = point.x;
    if (point.y > this->Max.y) this->Max.y = point.y;
    if (point.z > this->Max.z) this->Max.z = point.z;
  }

  void AddBox(const vtkBoundingBox& box)
  {
    if (!box.IsValid())
    {
      return;
    }
    this->AddPoint(box.GetMin());
    this->AddPoint(box.GetMax());
  }

  bool IsValid() const
  {
    return this->Valid;
  }

  vtkVec3 GetMin() const
  {
    return this->Min;
  }

  vtkVec3 GetMax() const
  {
    return this->Max;
  }

  vtkVec3 GetCenter() const
  {
    return vtkScale(vtkAdd(this->Min, this->Max), 0.5);
  }

private:
  bool Valid;
  vtkVec3 Min;
  vtkVec3 Max;
};

