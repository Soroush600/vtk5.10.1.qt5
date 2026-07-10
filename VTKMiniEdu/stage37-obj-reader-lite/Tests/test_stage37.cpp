#include "vtkOBJReader.h"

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
    return Fail("missing OBJ test data path");
  }

  vtkOBJReader reader;
  reader.SetFileName(argv[1]);
  reader.Update();

  vtkPolyData* output = reader.GetOutput();
  if (output->GetNumberOfPoints() != 4)
  {
    return Fail("OBJ reader should load v records as points");
  }

  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("OBJ reader should triangulate a quad face into two triangles");
  }

  const vtkVec3 p2 = output->GetPoint(2);
  if (!AlmostEqual(p2.x, 1.0) ||
      !AlmostEqual(p2.y, 1.0) ||
      !AlmostEqual(p2.z, 0.0))
  {
    return Fail("OBJ vertex coordinates were not loaded correctly");
  }

  const std::array<int, 3>& tri0 = output->GetTriangle(0);
  const std::array<int, 3>& tri1 = output->GetTriangle(1);
  if (tri0[0] != 0 || tri0[1] != 1 || tri0[2] != 2 ||
      tri1[0] != 0 || tri1[1] != 2 || tri1[2] != 3)
  {
    return Fail("OBJ face should be triangulated as a fan using 1-based indices");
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
