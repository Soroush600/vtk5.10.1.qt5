#pragma once

#include "vtkBoundingBox.h"
#include "vtkImageData.h"
#include "vtkTypes.h"

class vtkImageSliceMapper
{
public:
  vtkImageSliceMapper()
    : Input(0),
      SliceIndex(0),
      NumberOfSlicePoints(0),
      ScalarMinimum(0.0),
      ScalarMaximum(0.0)
  {
    this->ClearSlice();
  }

  void SetInputData(vtkImageData* input)
  {
    this->Input = input;
    this->ClearSlice();
  }

  vtkImageData* GetInput() const
  {
    return this->Input;
  }

  void SetSliceIndex(int index)
  {
    this->SliceIndex = index;
  }

  int GetSliceIndex() const
  {
    return this->SliceIndex;
  }

  bool UpdateSlice()
  {
    this->ClearSlice();
    if (!this->Input || !this->HasValidInput() ||
      this->SliceIndex < 0 || this->SliceIndex >= this->Input->GetDimension(2))
    {
      return false;
    }

    const int maxI = this->Input->GetDimension(0) - 1;
    const int maxJ = this->Input->GetDimension(1) - 1;
    const int k = this->SliceIndex;

    this->SlicePoints[0] = this->Input->GetPoint(0, 0, k);
    this->SlicePoints[1] = this->Input->GetPoint(maxI, 0, k);
    this->SlicePoints[2] = this->Input->GetPoint(maxI, maxJ, k);
    this->SlicePoints[3] = this->Input->GetPoint(0, maxJ, k);
    this->NumberOfSlicePoints = 4;

    for (int pointIndex = 0; pointIndex < this->NumberOfSlicePoints; ++pointIndex)
    {
      this->SliceBounds.AddPoint(this->SlicePoints[pointIndex]);
    }

    this->ScanScalarRange();
    return true;
  }

  int GetNumberOfSlicePoints() const
  {
    return this->NumberOfSlicePoints;
  }

  vtkVec3 GetSlicePoint(int index) const
  {
    if (index < 0 || index >= this->NumberOfSlicePoints)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->SlicePoints[index];
  }

  vtkBoundingBox GetSliceBounds() const
  {
    return this->SliceBounds;
  }

  double GetScalarMinimum() const
  {
    return this->ScalarMinimum;
  }

  double GetScalarMaximum() const
  {
    return this->ScalarMaximum;
  }

private:
  bool HasValidInput() const
  {
    return this->Input->GetDimension(0) > 0 &&
      this->Input->GetDimension(1) > 0 &&
      this->Input->GetDimension(2) > 0;
  }

  void ClearSlice()
  {
    for (int i = 0; i < 4; ++i)
    {
      this->SlicePoints[i] = vtkMakeVec3(0.0, 0.0, 0.0);
    }
    this->NumberOfSlicePoints = 0;
    this->SliceBounds.Reset();
    this->ScalarMinimum = 0.0;
    this->ScalarMaximum = 0.0;
  }

  void ScanScalarRange()
  {
    bool hasValue = false;
    for (int j = 0; j < this->Input->GetDimension(1); ++j)
    {
      for (int i = 0; i < this->Input->GetDimension(0); ++i)
      {
        const double value = this->Input->GetScalarValue(i, j, this->SliceIndex);
        if (!hasValue)
        {
          this->ScalarMinimum = value;
          this->ScalarMaximum = value;
          hasValue = true;
        }
        else
        {
          if (value < this->ScalarMinimum) this->ScalarMinimum = value;
          if (value > this->ScalarMaximum) this->ScalarMaximum = value;
        }
      }
    }
  }

  vtkImageData* Input;
  int SliceIndex;
  vtkVec3 SlicePoints[4];
  int NumberOfSlicePoints;
  vtkBoundingBox SliceBounds;
  double ScalarMinimum;
  double ScalarMaximum;
};
