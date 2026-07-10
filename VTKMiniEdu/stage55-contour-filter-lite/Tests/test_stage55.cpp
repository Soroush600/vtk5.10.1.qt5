#include "vtkContourFilter.h"
#include "vtkFloatArray.h"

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
  input.AddPoint(1.0, 0.0, 0.0);
  input.AddPoint(0.0, 1.0, 0.0);
  input.AddTriangle(0, 1, 2);

  vtkFloatArray scalars;
  scalars.SetName("values");
  scalars.SetNumberOfComponents(1);
  scalars.InsertNextValue(0.0);
  scalars.InsertNextValue(1.0);
  scalars.InsertNextValue(1.0);
  input.GetPointData()->SetScalars(&scalars);

  vtkContourFilter contour;
  contour.SetInputData(&input);
  contour.SetValue(0.5);
  contour.Update();

  vtkPolyData* output = contour.GetOutput();
  if (output->GetNumberOfPoints() != 2)
  {
    return Fail("contour filter should create two interpolated points for one crossing triangle");
  }
  if (output->GetNumberOfLines() != 1)
  {
    return Fail("contour filter should create one line segment");
  }

  const std::array<int, 2>& line = output->GetLine(0);
  if (line[0] != 0 || line[1] != 1)
  {
    return Fail("contour filter should connect the two generated contour points");
  }

  return 0;
}
