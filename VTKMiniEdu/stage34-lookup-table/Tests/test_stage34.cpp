#include "vtkFloatArray.h"
#include "vtkLookupTable.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"

#include <cmath>
#include <iostream>
#include <string>

namespace
{
bool AlmostEqual(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}

int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkLookupTable table;
  table.SetTableRange(0.0, 10.0);
  table.SetBelowRangeColor(0.1, 0.2, 0.3);
  table.SetAboveRangeColor(0.8, 0.7, 0.6);
  table.SetColorRange(0.0, 1.0, 0.0, 1.0, 1.0, 0.0);

  vtkVec3 middle = table.MapValue(5.0);
  if (!AlmostEqual(middle.x, 0.5) ||
      !AlmostEqual(middle.y, 1.0) ||
      !AlmostEqual(middle.z, 0.0))
  {
    return Fail("lookup table should linearly interpolate between configured colors");
  }

  vtkVec3 below = table.MapValue(-1.0);
  if (!AlmostEqual(below.x, 0.1) ||
      !AlmostEqual(below.y, 0.2) ||
      !AlmostEqual(below.z, 0.3))
  {
    return Fail("lookup table should use below-range color");
  }

  vtkVec3 above = table.MapValue(11.0);
  if (!AlmostEqual(above.x, 0.8) ||
      !AlmostEqual(above.y, 0.7) ||
      !AlmostEqual(above.z, 0.6))
  {
    return Fail("lookup table should use above-range color");
  }

  vtkPolyData polyData;
  const int p0 = polyData.AddPoint(0.0, 0.0, 0.0);
  const int p1 = polyData.AddPoint(1.0, 0.0, 0.0);
  const int p2 = polyData.AddPoint(0.0, 1.0, 0.0);
  polyData.AddTriangle(p0, p1, p2);

  vtkFloatArray scalars;
  scalars.SetName("temperature");
  scalars.InsertNextValue(0.0);
  scalars.InsertNextValue(5.0);
  scalars.InsertNextValue(10.0);
  polyData.GetPointData()->SetScalars(&scalars);

  vtkOpenGLPolyDataMapper mapper;
  vtkProperty property;
  mapper.SetInputData(&polyData);
  mapper.SetLookupTable(&table);
  mapper.PrepareModernResources(&property);

  vtkOpenGLBufferObject* colorBuffer = mapper.GetColorBuffer();
  const double expected[] = {
    0.0, 1.0, 0.0,
    0.5, 1.0, 0.0,
    1.0, 1.0, 0.0
  };
  for (int i = 0; i < 9; ++i)
  {
    if (!AlmostEqual(colorBuffer->GetValue(i), expected[i]))
    {
      return Fail("mapper should use configured lookup table colors");
    }
  }

  if (mapper.GetLookupTable() != &table)
  {
    return Fail("mapper should return the configured lookup table");
  }

  return 0;
}
