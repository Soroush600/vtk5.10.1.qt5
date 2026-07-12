#pragma once

#include "vtkBoundingBox.h"
#include "vtkPolyData.h"
#include "vtkTypes.h"

#include <cmath>
#include <string>

class vtkGoldenDataTest
{
public:
  struct Summary
  {
    Summary()
      : NumberOfPoints(0),
        NumberOfCells(0),
        BoundsValid(false),
        BoundsMin(vtkMakeVec3(0.0, 0.0, 0.0)),
        BoundsMax(vtkMakeVec3(0.0, 0.0, 0.0))
    {
    }

    int NumberOfPoints;
    int NumberOfCells;
    bool BoundsValid;
    vtkVec3 BoundsMin;
    vtkVec3 BoundsMax;
  };

  vtkGoldenDataTest()
    : BoundsTolerance(0.0),
      LastFailureReason("")
  {
  }

  void SetBoundsTolerance(double value)
  {
    this->BoundsTolerance = value >= 0.0 ? value : 0.0;
  }

  double GetBoundsTolerance() const
  {
    return this->BoundsTolerance;
  }

  const char* GetLastFailureReason() const
  {
    return this->LastFailureReason.c_str();
  }

  Summary Capture(const vtkPolyData* data) const
  {
    Summary summary;
    if (!data)
    {
      return summary;
    }

    summary.NumberOfPoints = data->GetNumberOfPoints();
    summary.NumberOfCells = data->GetNumberOfCells();
    const vtkBoundingBox bounds = data->GetBounds();
    summary.BoundsValid = bounds.IsValid();
    summary.BoundsMin = bounds.GetMin();
    summary.BoundsMax = bounds.GetMax();
    return summary;
  }

  bool Compare(const Summary& expected, const vtkPolyData* actual)
  {
    this->LastFailureReason = "";
    const Summary observed = this->Capture(actual);

    if (expected.NumberOfPoints != observed.NumberOfPoints)
    {
      this->LastFailureReason = "points";
      return false;
    }
    if (expected.NumberOfCells != observed.NumberOfCells)
    {
      this->LastFailureReason = "cells";
      return false;
    }
    if (expected.BoundsValid != observed.BoundsValid)
    {
      this->LastFailureReason = "bounds";
      return false;
    }
    if (expected.BoundsValid &&
      (!this->Vec3AlmostEqual(expected.BoundsMin, observed.BoundsMin) ||
       !this->Vec3AlmostEqual(expected.BoundsMax, observed.BoundsMax)))
    {
      this->LastFailureReason = "bounds";
      return false;
    }
    return true;
  }

private:
  bool Vec3AlmostEqual(vtkVec3 a, vtkVec3 b) const
  {
    return std::fabs(a.x - b.x) <= this->BoundsTolerance &&
      std::fabs(a.y - b.y) <= this->BoundsTolerance &&
      std::fabs(a.z - b.z) <= this->BoundsTolerance;
  }

  double BoundsTolerance;
  std::string LastFailureReason;
};
