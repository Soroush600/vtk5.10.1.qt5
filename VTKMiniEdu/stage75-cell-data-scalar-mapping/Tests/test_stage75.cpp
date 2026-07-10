#include "vtkFloatArray.h"
#include "vtkLookupTable.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"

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

bool Near(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}
}

int main()
{
  vtkPolyData polyData;
  const int p0 = polyData.AddPoint(0.0, 0.0, 0.0);
  const int p1 = polyData.AddPoint(1.0, 0.0, 0.0);
  const int p2 = polyData.AddPoint(0.0, 1.0, 0.0);
  polyData.AddTriangle(p0, p1, p2);

  vtkFloatArray cellScalars;
  cellScalars.SetName("cell-scalars");
  cellScalars.SetNumberOfComponents(1);
  cellScalars.InsertNextValue(0.75);
  polyData.GetCellData()->SetScalars(&cellScalars);

  vtkLookupTable table;
  table.SetTableRange(0.0, 1.0);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.SetLookupTable(&table);
  mapper.BuildBufferObjects();

  vtkOpenGLBufferObject* colors = mapper.GetColorBuffer();
  if (colors->GetNumberOfTuples() != 3)
  {
    return Fail("one triangle cell scalar should produce one color per triangle vertex");
  }

  const vtkVec3 expected = table.MapValue(0.75);
  for (int tuple = 0; tuple < 3; ++tuple)
  {
    const int base = tuple * 3;
    if (!Near(colors->GetValue(base), expected.x) ||
        !Near(colors->GetValue(base + 1), expected.y) ||
        !Near(colors->GetValue(base + 2), expected.z))
    {
      return Fail("cell scalar color should be copied to every vertex produced by the cell");
    }
  }

  return 0;
}
