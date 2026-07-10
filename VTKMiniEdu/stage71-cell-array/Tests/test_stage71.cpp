#include "vtkCellArray.h"
#include "vtkPolyData.h"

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
  vtkCellArray cells;
  int first[2] = { 3, 7 };
  int second[3] = { 1, 2, 4 };
  cells.InsertNextCell(2, first);
  cells.InsertNextCell(3, second);

  if (cells.GetNumberOfCells() != 2)
  {
    return Fail("cell array should store inserted cells");
  }
  if (cells.GetNumberOfIds(1) != 3 || cells.GetId(1, 2) != 4)
  {
    return Fail("cell array should preserve variable length point id lists");
  }

  vtkPolyData polyData;
  const int p0 = polyData.AddPoint(0.0, 0.0, 0.0);
  const int p1 = polyData.AddPoint(1.0, 0.0, 0.0);
  polyData.AddLine(p0, p1);

  vtkCellArray* lines = polyData.GetLines();
  if (!lines || lines->GetNumberOfCells() != 1)
  {
    return Fail("polydata should expose lines through vtkCellArray");
  }
  if (lines->GetNumberOfIds(0) != 2 || lines->GetId(0, 0) != p0 || lines->GetId(0, 1) != p1)
  {
    return Fail("polydata line cell array should contain the line point ids");
  }

  polyData.Clear();
  if (polyData.GetLines()->GetNumberOfCells() != 0)
  {
    return Fail("polydata clear should clear the line cell array");
  }

  return 0;
}
