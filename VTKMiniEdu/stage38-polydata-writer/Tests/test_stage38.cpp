#include "vtkPolyDataReader.h"
#include "vtkPolyDataWriter.h"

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
    return Fail("missing output file path");
  }

  vtkPolyData input;
  const int p0 = input.AddPoint(0.0, 0.0, 0.0);
  const int p1 = input.AddPoint(1.0, 0.0, 0.0);
  const int p2 = input.AddPoint(0.0, 1.0, 0.0);
  const int p3 = input.AddPoint(0.0, 0.0, 1.0);
  input.AddTriangle(p0, p1, p2);
  input.AddTriangle(p0, p2, p3);

  vtkPolyDataWriter writer;
  writer.SetFileName(argv[1]);
  writer.SetInputData(&input);
  writer.Write();

  if (writer.GetWriteCount() != 1)
  {
    return Fail("writer should record one successful Write call");
  }

  vtkPolyDataReader reader;
  reader.SetFileName(argv[1]);
  reader.Update();

  vtkPolyData* output = reader.GetOutput();
  if (output->GetNumberOfPoints() != 4)
  {
    return Fail("writer should preserve point count");
  }

  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("writer should preserve triangle count");
  }

  const vtkVec3 p3Out = output->GetPoint(3);
  if (!AlmostEqual(p3Out.x, 0.0) ||
      !AlmostEqual(p3Out.y, 0.0) ||
      !AlmostEqual(p3Out.z, 1.0))
  {
    return Fail("writer should preserve point coordinates");
  }

  const std::array<int, 3>& tri1 = output->GetTriangle(1);
  if (tri1[0] != 0 || tri1[1] != 2 || tri1[2] != 3)
  {
    return Fail("writer should preserve triangle indices");
  }

  return 0;
}
