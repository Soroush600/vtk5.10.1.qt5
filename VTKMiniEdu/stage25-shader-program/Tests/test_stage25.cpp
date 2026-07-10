#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkShaderProgram.h"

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
  vtkShaderProgram program;
  expect(!program.GetLinked(), "new shader program should not be linked");

  program.SetVertexShaderSource("attribute vec3 vertexMC; void main() {}");
  program.SetFragmentShaderSource("void main() {}");
  expect(program.CompileAndLink(), "valid shader sources should link");
  expect(program.GetLinked(), "program should remember linked state");
  expect(program.GetAttributeLocation("vertexMC") == 0, "vertexMC should get first attribute location");
  expect(program.GetAttributeLocation("normalMC") == 1, "new attributes should get stable locations");
  expect(program.GetAttributeLocation("normalMC") == 1, "attribute location should be stable");

  program.SetUniform("diffuseColor", 1.0, 0.5, 0.25);
  expect(program.HasUniform("diffuseColor"), "program should store uniform by name");
  expect(program.GetUniform("diffuseColor").x == 1.0, "uniform x should match");
  expect(program.GetUniform("diffuseColor").y == 0.5, "uniform y should match");
  expect(program.GetUniform("diffuseColor").z == 0.25, "uniform z should match");

  vtkShaderProgram invalidProgram;
  invalidProgram.SetVertexShaderSource("");
  invalidProgram.SetFragmentShaderSource("void main() {}");
  expect(!invalidProgram.CompileAndLink(), "empty shader source should not link");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.BuildShaderProgram();
  expect(mapper.GetShaderProgram()->GetLinked(), "mapper should build a linked default shader");
  expect(mapper.GetShaderProgram()->GetAttributeLocation("vertexMC") == 0,
    "mapper shader should expose vertexMC attribute");

  return 0;
}
