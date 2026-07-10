#include "vtkLight.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"

#include <cstdlib>
#include <iostream>

namespace
{
void expect(bool value, const char* message)
{
  if (!value)
  {
    std::cerr << message << std::endl;
    std::exit(1);
  }
}
}

int main()
{
  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);
  mesh.AddPointNormal(vtkMakeVec3(0.0, 0.0, 1.0));
  mesh.AddPointNormal(vtkMakeVec3(0.0, 0.0, 1.0));
  mesh.AddPointNormal(vtkMakeVec3(0.0, 0.0, 1.0));

  vtkProperty property;
  property.SetColor(0.2, 0.4, 0.6);

  vtkLight light;
  light.SetPosition(0.0, 0.0, 4.0);
  light.SetColor(1.0, 0.9, 0.8);
  light.SetIntensity(0.5);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.SetLight(&light);
  mapper.Render(&property);

  expect(mapper.GetNormalBuffer()->GetNumberOfTuples() == 3,
    "mapper should upload one normal per expanded vertex");
  expect(mapper.GetNormalBuffer()->GetNumberOfComponents() == 3,
    "normal buffer should store xyz normals");
  expect(mapper.GetVertexArrayObject()->HasAttribute("normalMC"),
    "VAO should bind normalMC attribute");
  expect(mapper.GetVertexArrayObject()->GetAttributeBuffer("normalMC") == mapper.GetNormalBuffer(),
    "normalMC should use mapper normal buffer");
  expect(mapper.GetShaderProgram()->HasUniform("lightDirection"),
    "shader should receive light direction uniform");
  expect(mapper.GetShaderProgram()->HasUniform("lightColor"),
    "shader should receive light color uniform");
  expect(mapper.GetShaderProgram()->GetUniform("lightColor").x == 0.5,
    "light color uniform should include light intensity");
  expect(mapper.GetShaderProgram()->GetAttributeLocation("normalMC") == 1,
    "normalMC should get a stable second attribute location");

  return 0;
}
