#include "vtkFloatArray.h"
#include "vtkPolyData.h"

#include <iostream>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  vtkPolyData input;
  int p0 = input.AddPoint(0.0, 0.0, 0.0);
  int p1 = input.AddPoint(1.0, 0.0, 0.0);
  int p2 = input.AddPoint(0.0, 1.0, 0.0);
  input.AddTriangle(p0, p1, p2);

  vtkFloatArray pointScalars;
  pointScalars.SetName("point-scalars");
  pointScalars.InsertNextValue(1.0);
  pointScalars.InsertNextValue(2.0);
  pointScalars.InsertNextValue(3.0);
  input.GetPointData()->SetScalars(&pointScalars);

  vtkFloatArray cellScalars;
  cellScalars.SetName("cell-scalars");
  cellScalars.InsertNextValue(9.0);
  input.GetCellData()->SetScalars(&cellScalars);

  vtkPolyData shallow;
  shallow.ShallowCopy(&input);

  vtkPolyData deep;
  deep.DeepCopy(&input);

  pointScalars.SetComponent(0, 0, 42.0);
  cellScalars.SetComponent(0, 0, 77.0);

  int failed = 0;
  failed |= Expect(shallow.GetNumberOfPoints() == 3, "ShallowCopy should copy structure");
  failed |= Expect(deep.GetNumberOfTriangles() == 1, "DeepCopy should copy structure");
  failed |= Expect(shallow.GetPointData()->GetScalars() == &pointScalars, "ShallowCopy should share point scalars");
  failed |= Expect(shallow.GetCellData()->GetScalars() == &cellScalars, "ShallowCopy should share cell scalars");
  failed |= Expect(deep.GetPointData()->GetScalars() != &pointScalars, "DeepCopy should clone point scalars");
  failed |= Expect(deep.GetCellData()->GetScalars() != &cellScalars, "DeepCopy should clone cell scalars");
  failed |= Expect(deep.GetPointData()->GetScalars()->GetNumberOfTuples() == 3, "DeepCopy should preserve point scalar tuple count");
  failed |= Expect(deep.GetPointData()->GetScalars()->GetComponent(0, 0) == 1.0, "DeepCopy should preserve original point scalar value");
  failed |= Expect(deep.GetCellData()->GetScalars()->GetComponent(0, 0) == 9.0, "DeepCopy should preserve original cell scalar value");

  return failed;
}
