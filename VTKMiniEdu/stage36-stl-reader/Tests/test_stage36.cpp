#include "vtkSTLReader.h"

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
    return Fail("missing STL test data path");
  }

  vtkSTLReader reader;
  reader.SetFileName(argv[1]);
  reader.Update();

  vtkPolyData* output = reader.GetOutput();
  if (output->GetNumberOfPoints() != 6)
  {
    return Fail("ASCII STL reader should create three points for each facet");
  }

  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("ASCII STL reader should create one triangle for each facet");
  }

  const std::array<int, 3>& tri0 = output->GetTriangle(0);
  if (tri0[0] != 0 || tri0[1] != 1 || tri0[2] != 2)
  {
    return Fail("first STL facet should become triangle 0,1,2");
  }

  const vtkVec3 p5 = output->GetPoint(5);
  if (!AlmostEqual(p5.x, 0.0) ||
      !AlmostEqual(p5.y, 0.0) ||
      !AlmostEqual(p5.z, 1.0))
  {
    return Fail("last STL vertex coordinates were not loaded correctly");
  }

  if (reader.GetExecuteCount() != 1)
  {
    return Fail("reader should execute once after initial Update");
  }

  reader.Update();
  if (reader.GetExecuteCount() != 1)
  {
    return Fail("reader should use pipeline cache when file name did not change");
  }

  return 0;
}
