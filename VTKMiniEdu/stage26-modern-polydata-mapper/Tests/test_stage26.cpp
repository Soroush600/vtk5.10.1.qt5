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
  mesh.AddPoint(1.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);
  mesh.AddTriangle(1, 3, 2);

  vtkProperty property;
  property.SetColor(0.25, 0.50, 0.75);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  expect(mapper.GetDrawCallCount() == 0, "new mapper should not record draw calls");

  mapper.Render(&property);

  expect(mapper.GetDrawCallCount() == 1, "Render should record one modern draw call");
  expect(mapper.GetLastDrawVertexCount() == 6, "draw call should use expanded triangle vertices");
  expect(mapper.GetShaderProgram()->GetLinked(), "Render should build shader program");
  expect(mapper.GetVertexArrayObject()->HasAttribute("vertexMC"), "Render should bind vertex attribute");
  expect(mapper.GetVertexBuffer()->GetNumberOfTuples() == 6, "Render should build vertex buffer");
  expect(mapper.GetShaderProgram()->HasUniform("diffuseColor"), "Render should set diffuse color uniform");
  expect(mapper.GetShaderProgram()->GetUniform("diffuseColor").z == 0.75,
    "diffuse color uniform should come from property");

  mapper.Render(&property);
  expect(mapper.GetDrawCallCount() == 2, "second Render should record another draw call");
  expect(mapper.GetVertexBuffer()->GetUploadCount() == 1,
    "unchanged input should keep cached vertex buffer");

  return 0;
}
