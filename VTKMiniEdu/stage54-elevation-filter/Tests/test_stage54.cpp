#include "vtkElevationFilter.h"
#include "vtkFloatArray.h"

#include <cmath>
#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkPolyData input;
  input.AddPoint(0.0, 0.0, 0.0);
  input.AddPoint(0.0, 0.0, 5.0);
  input.AddPoint(0.0, 0.0, 10.0);
  input.AddTriangle(0, 1, 2);

  vtkElevationFilter elevation;
  elevation.SetInputData(&input);
  elevation.SetLowPoint(0.0, 0.0, 0.0);
  elevation.SetHighPoint(0.0, 0.0, 10.0);
  elevation.Update();

  vtkPolyData* output = elevation.GetOutput();
  vtkFloatArray* scalars = static_cast<vtkFloatArray*>(output->GetPointData()->GetScalars());
  if (!scalars || scalars->GetNumberOfTuples() != 3)
  {
    return Fail("elevation filter should generate one scalar per point");
  }
  if (std::fabs(scalars->GetValue(0) - 0.0) > 1e-6 ||
      std::fabs(scalars->GetValue(1) - 0.5) > 1e-6 ||
      std::fabs(scalars->GetValue(2) - 1.0) > 1e-6)
  {
    return Fail("elevation filter should normalize projection between low and high points");
  }
  if (output->GetNumberOfTriangles() != 1)
  {
    return Fail("elevation filter should preserve input triangles");
  }

  return 0;
}
