#pragma once

#include <cmath>

struct vtkVec3
{
  double x;
  double y;
  double z;
};

inline vtkVec3 vtkMakeVec3(double x, double y, double z)
{
  vtkVec3 v = { x, y, z };
  return v;
}

inline vtkVec3 vtkNormalize(vtkVec3 v)
{
  const double len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
  if (len == 0.0)
  {
    return vtkMakeVec3(0.0, 0.0, 1.0);
  }
  return vtkMakeVec3(v.x / len, v.y / len, v.z / len);
}

