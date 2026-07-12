#pragma once

#include "vtkTypes.h"

class vtkMatrix4x4
{
public:
  vtkMatrix4x4()
  {
    this->Identity();
  }

  void Identity()
  {
    for (int r = 0; r < 4; ++r)
    {
      for (int c = 0; c < 4; ++c)
      {
        this->Elements[r][c] = (r == c) ? 1.0 : 0.0;
      }
    }
  }

  void SetElement(int row, int column, double value)
  {
    this->Elements[row][column] = value;
  }

  double GetElement(int row, int column) const
  {
    return this->Elements[row][column];
  }

  void DeepCopy(const vtkMatrix4x4& other)
  {
    for (int r = 0; r < 4; ++r)
    {
      for (int c = 0; c < 4; ++c)
      {
        this->Elements[r][c] = other.Elements[r][c];
      }
    }
  }

  static vtkMatrix4x4 Multiply(const vtkMatrix4x4& a, const vtkMatrix4x4& b)
  {
    vtkMatrix4x4 result;
    for (int r = 0; r < 4; ++r)
    {
      for (int c = 0; c < 4; ++c)
      {
        double value = 0.0;
        for (int k = 0; k < 4; ++k)
        {
          value += a.Elements[r][k] * b.Elements[k][c];
        }
        result.Elements[r][c] = value;
      }
    }
    return result;
  }

  vtkVec3 MultiplyPoint(vtkVec3 point) const
  {
    const double x = point.x;
    const double y = point.y;
    const double z = point.z;
    const double w = 1.0;
    const double outX =
      this->Elements[0][0] * x + this->Elements[0][1] * y + this->Elements[0][2] * z + this->Elements[0][3] * w;
    const double outY =
      this->Elements[1][0] * x + this->Elements[1][1] * y + this->Elements[1][2] * z + this->Elements[1][3] * w;
    const double outZ =
      this->Elements[2][0] * x + this->Elements[2][1] * y + this->Elements[2][2] * z + this->Elements[2][3] * w;
    const double outW =
      this->Elements[3][0] * x + this->Elements[3][1] * y + this->Elements[3][2] * z + this->Elements[3][3] * w;
    if (outW != 0.0 && outW != 1.0)
    {
      return vtkMakeVec3(outX / outW, outY / outW, outZ / outW);
    }
    return vtkMakeVec3(outX, outY, outZ);
  }

  void ToOpenGLColumnMajor(double out[16]) const
  {
    for (int c = 0; c < 4; ++c)
    {
      for (int r = 0; r < 4; ++r)
      {
        out[c * 4 + r] = this->Elements[r][c];
      }
    }
  }

private:
  double Elements[4][4];
};

