#include "vtkCellData.h"
#include "vtkFloatArray.h"
#include "vtkPointData.h"
#include "vtkPolyData.h"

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
  vtkPolyData polyData;
  const unsigned long initialMTime = polyData.GetMTime();

  vtkFloatArray temperature;
  temperature.SetName("temperature");
  temperature.InsertNextValue(10.0);
  temperature.InsertNextValue(20.0);

  polyData.GetPointData()->SetScalars(&temperature);

  if (polyData.GetPointData()->GetScalars() != &temperature)
  {
    return Fail("point scalars were not stored");
  }

  if (polyData.GetPointData()->GetArray("temperature") != &temperature)
  {
    return Fail("point data array lookup by name failed");
  }

  if (polyData.GetMTime() <= initialMTime)
  {
    return Fail("setting point data should modify the owning polydata");
  }

  vtkFloatArray normals;
  normals.SetName("Normals");
  normals.SetNumberOfComponents(3);
  normals.InsertNextTuple3(0.0, 0.0, 1.0);
  normals.InsertNextTuple3(0.0, 1.0, 0.0);

  polyData.GetPointData()->SetNormals(&normals);

  if (polyData.GetPointData()->GetNormals() != &normals)
  {
    return Fail("point normals were not stored");
  }

  if (!AlmostEqual(polyData.GetPointData()->GetNormals()->GetComponent(1, 1), 1.0))
  {
    return Fail("normal tuple component access failed through point data");
  }

  vtkFloatArray cellIds;
  cellIds.SetName("cellIds");
  cellIds.InsertNextValue(7.0);

  polyData.GetCellData()->SetScalars(&cellIds);

  if (polyData.GetCellData()->GetScalars() != &cellIds)
  {
    return Fail("cell scalars were not stored");
  }

  if (polyData.GetCellData()->GetArray("cellIds") != &cellIds)
  {
    return Fail("cell data array lookup by name failed");
  }

  if (polyData.GetCellData()->GetArray("missing") != 0)
  {
    return Fail("missing cell array lookup should return null");
  }

  return 0;
}
