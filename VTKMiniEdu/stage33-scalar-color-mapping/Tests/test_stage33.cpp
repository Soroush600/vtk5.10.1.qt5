#include "vtkFloatArray.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"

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
  const int p0 = polyData.AddPoint(0.0, 0.0, 0.0);
  const int p1 = polyData.AddPoint(1.0, 0.0, 0.0);
  const int p2 = polyData.AddPoint(0.0, 1.0, 0.0);
  polyData.AddTriangle(p0, p1, p2);

  vtkFloatArray scalars;
  scalars.SetName("temperature");
  scalars.InsertNextValue(0.0);
  scalars.InsertNextValue(5.0);
  scalars.InsertNextValue(10.0);
  polyData.GetPointData()->SetScalars(&scalars);

  vtkOpenGLPolyDataMapper mapper;
  vtkProperty property;
  mapper.SetInputData(&polyData);
  mapper.PrepareModernResources(&property);

  vtkOpenGLBufferObject* colorBuffer = mapper.GetColorBuffer();
  if (colorBuffer->GetNumberOfComponents() != 3)
  {
    return Fail("color buffer should contain RGB tuples");
  }

  if (colorBuffer->GetNumberOfTuples() != 3)
  {
    return Fail("color buffer should have one tuple for each expanded triangle vertex");
  }

  const double expected[] = {
    0.0, 0.0, 1.0,
    0.5, 0.0, 0.5,
    1.0, 0.0, 0.0
  };
  for (int i = 0; i < 9; ++i)
  {
    if (!AlmostEqual(colorBuffer->GetValue(i), expected[i]))
    {
      return Fail("scalar color mapping did not produce the expected blue-to-red ramp");
    }
  }

  if (!mapper.GetVertexArrayObject()->HasAttribute("scalarColor"))
  {
    return Fail("scalarColor attribute was not bound to the vertex array object");
  }

  if (mapper.GetShaderProgram()->GetAttributeLocation("scalarColor") < 0)
  {
    return Fail("shader program did not expose scalarColor attribute");
  }

  return 0;
}
