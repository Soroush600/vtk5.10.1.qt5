#pragma once

#include <cmath>

const int VTK_EMPTY_CELL = 0;
const int VTK_VERTEX = 1;
const int VTK_POLY_VERTEX = 2;
const int VTK_LINE = 3;
const int VTK_POLY_LINE = 4;
const int VTK_TRIANGLE = 5;
const int VTK_TRIANGLE_STRIP = 6;
const int VTK_POLYGON = 7;
const int VTK_TETRA = 10;
const int VTK_HEXAHEDRON = 12;
const int VTK_QUAD = 9;

const int VTK_DATA_OBJECT = 0;
const int VTK_POLY_DATA = 1;
const int VTK_IMAGE_DATA = 6;
const int VTK_STRUCTURED_GRID = 2;
const int VTK_RECTILINEAR_GRID = 3;
const int VTK_UNSTRUCTURED_GRID = 4;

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

inline vtkVec3 vtkAdd(vtkVec3 a, vtkVec3 b)
{
  return vtkMakeVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline vtkVec3 vtkSubtract(vtkVec3 a, vtkVec3 b)
{
  return vtkMakeVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline vtkVec3 vtkScale(vtkVec3 v, double s)
{
  return vtkMakeVec3(v.x * s, v.y * s, v.z * s);
}

inline double vtkDot(vtkVec3 a, vtkVec3 b)
{
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline vtkVec3 vtkCross(vtkVec3 a, vtkVec3 b)
{
  return vtkMakeVec3(
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x);
}

inline double vtkLength(vtkVec3 v)
{
  return std::sqrt(vtkDot(v, v));
}

inline vtkVec3 vtkRotateAroundAxis(vtkVec3 vector, vtkVec3 axis, double degrees)
{
  const double radians = degrees * 3.14159265358979323846 / 180.0;
  const vtkVec3 n = vtkNormalize(axis);
  const double c = std::cos(radians);
  const double s = std::sin(radians);
  const vtkVec3 term1 = vtkScale(vector, c);
  const vtkVec3 term2 = vtkScale(vtkCross(n, vector), s);
  const vtkVec3 term3 = vtkScale(n, vtkDot(n, vector) * (1.0 - c));
  return vtkAdd(vtkAdd(term1, term2), term3);
}
