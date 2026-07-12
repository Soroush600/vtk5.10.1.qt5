#ifndef MINI_VTK_LOOKUP_TABLE_H
#define MINI_VTK_LOOKUP_TABLE_H

#include "vtkTypes.h"

class vtkLookupTable
{
public:
  vtkLookupTable()
    : RangeMin(0.0)
    , RangeMax(1.0)
    , LowColor(vtkMakeVec3(0.0, 0.0, 1.0))
    , HighColor(vtkMakeVec3(1.0, 0.0, 0.0))
    , BelowRangeColor(vtkMakeVec3(0.0, 0.0, 1.0))
    , AboveRangeColor(vtkMakeVec3(1.0, 0.0, 0.0))
  {
  }

  void SetTableRange(double minimum, double maximum)
  {
    this->RangeMin = minimum;
    this->RangeMax = maximum;
  }

  void GetTableRange(double range[2]) const
  {
    range[0] = this->RangeMin;
    range[1] = this->RangeMax;
  }

  void SetColorRange(double lowR, double lowG, double lowB,
    double highR, double highG, double highB)
  {
    this->LowColor = vtkMakeVec3(lowR, lowG, lowB);
    this->HighColor = vtkMakeVec3(highR, highG, highB);
  }

  void SetBelowRangeColor(double r, double g, double b)
  {
    this->BelowRangeColor = vtkMakeVec3(r, g, b);
  }

  void SetAboveRangeColor(double r, double g, double b)
  {
    this->AboveRangeColor = vtkMakeVec3(r, g, b);
  }

  vtkVec3 MapValue(double value) const
  {
    if (value < this->RangeMin)
    {
      return this->BelowRangeColor;
    }
    if (value > this->RangeMax)
    {
      return this->AboveRangeColor;
    }

    double t = 0.0;
    if (this->RangeMax > this->RangeMin)
    {
      t = (value - this->RangeMin) / (this->RangeMax - this->RangeMin);
    }
    if (t < 0.0)
    {
      t = 0.0;
    }
    if (t > 1.0)
    {
      t = 1.0;
    }

    return vtkMakeVec3(
      this->LowColor.x + (this->HighColor.x - this->LowColor.x) * t,
      this->LowColor.y + (this->HighColor.y - this->LowColor.y) * t,
      this->LowColor.z + (this->HighColor.z - this->LowColor.z) * t);
  }

private:
  double RangeMin;
  double RangeMax;
  vtkVec3 LowColor;
  vtkVec3 HighColor;
  vtkVec3 BelowRangeColor;
  vtkVec3 AboveRangeColor;
};

#endif
