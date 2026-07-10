#include "vtkPolyDataReader.h"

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

int main(int argc, char** argv)
{
  if (argc < 2)
  {
    return Fail("missing test data path");
  }

  vtkPolyDataReader reader;
  reader.SetFileName(argv[1]);
  reader.Update();

  vtkPolyData* output = reader.GetOutput();
  if (output->GetNumberOfPoints() != 4)
  {
    return Fail("reader should load all points");
  }

  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("reader should load all triangles");
  }

  const vtkVec3 p3 = output->GetPoint(3);
  if (!AlmostEqual(p3.x, 0.0) ||
      !AlmostEqual(p3.y, 0.0) ||
      !AlmostEqual(p3.z, 1.0))
  {
    return Fail("reader loaded incorrect point coordinates");
  }

  const std::array<int, 3>& tri1 = output->GetTriangle(1);
  if (tri1[0] != 0 || tri1[1] != 2 || tri1[2] != 3)
  {
    return Fail("reader loaded incorrect triangle indices");
  }

  if (reader.GetExecuteCount() != 1)
  {
    return Fail("reader should execute exactly once after initial Update");
  }

  reader.Update();
  if (reader.GetExecuteCount() != 1)
  {
    return Fail("reader should use pipeline cache when file name did not change");
  }

  return 0;
}
