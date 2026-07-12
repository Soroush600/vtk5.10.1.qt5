#pragma once

#include "vtkImageBuffer.h"

#include <cstdlib>

class vtkRegressionImageTestLite
{
public:
  vtkRegressionImageTestLite()
    : PixelTolerance(0),
      ComponentTolerance(0),
      DifferentPixelCount(0),
      MaximumDifference(0)
  {
  }

  void SetPixelTolerance(int value)
  {
    this->PixelTolerance = value >= 0 ? value : 0;
  }

  int GetPixelTolerance() const
  {
    return this->PixelTolerance;
  }

  void SetComponentTolerance(int value)
  {
    this->ComponentTolerance = value >= 0 ? value : 0;
  }

  int GetComponentTolerance() const
  {
    return this->ComponentTolerance;
  }

  int GetDifferentPixelCount() const
  {
    return this->DifferentPixelCount;
  }

  int GetMaximumDifference() const
  {
    return this->MaximumDifference;
  }

  bool Compare(const vtkImageBuffer* baseline, const vtkImageBuffer* test)
  {
    this->DifferentPixelCount = 0;
    this->MaximumDifference = 0;

    if (!baseline || !test)
    {
      return false;
    }
    if (baseline->GetWidth() != test->GetWidth() ||
      baseline->GetHeight() != test->GetHeight() ||
      baseline->GetComponents() != test->GetComponents())
    {
      return false;
    }

    for (int y = 0; y < baseline->GetHeight(); ++y)
    {
      for (int x = 0; x < baseline->GetWidth(); ++x)
      {
        bool pixelDifferent = false;
        for (int c = 0; c < baseline->GetComponents(); ++c)
        {
          const int a = static_cast<int>(baseline->GetPixelComponent(x, y, c));
          const int b = static_cast<int>(test->GetPixelComponent(x, y, c));
          const int diff = std::abs(a - b);
          if (diff > this->MaximumDifference)
          {
            this->MaximumDifference = diff;
          }
          if (diff > 0)
          {
            pixelDifferent = true;
          }
        }
        if (pixelDifferent)
        {
          ++this->DifferentPixelCount;
        }
      }
    }

    return this->DifferentPixelCount <= this->PixelTolerance &&
      this->MaximumDifference <= this->ComponentTolerance;
  }

private:
  int PixelTolerance;
  int ComponentTolerance;
  int DifferentPixelCount;
  int MaximumDifference;
};
