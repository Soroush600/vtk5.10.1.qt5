#include "vtkOpenGLBufferObject.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkOpenGLVertexArrayObject.h"
#include "vtkPolyData.h"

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
  vtkOpenGLBufferObject vertexBuffer;
  const double points[] = {
    0.0, 0.0, 0.0,
    1.0, 0.0, 0.0
  };
  vertexBuffer.Upload(points, 2, 3);

  vtkOpenGLVertexArrayObject vao;
  expect(!vao.GetIsBound(), "new VAO should not be bound");
  expect(vao.GetNumberOfAttributes() == 0, "new VAO should have no attributes");

  vao.Bind();
  expect(vao.GetIsBound(), "Bind should mark VAO as bound");
  vao.AddAttributeArray("vertexMC", &vertexBuffer, 3);
  expect(vao.GetNumberOfAttributes() == 1, "VAO should store attribute binding");
  expect(vao.HasAttribute("vertexMC"), "VAO should find bound attribute by name");
  expect(vao.GetAttributeComponents("vertexMC") == 3, "VAO should store component count");
  expect(vao.GetAttributeBuffer("vertexMC") == &vertexBuffer, "VAO should store buffer pointer");
  vao.Release();
  expect(!vao.GetIsBound(), "Release should mark VAO as unbound");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.BuildBufferObjects();
  mapper.BindVertexArray();

  vtkOpenGLVertexArrayObject* mapperVao = mapper.GetVertexArrayObject();
  expect(mapperVao->HasAttribute("vertexMC"), "mapper VAO should bind vertexMC attribute");
  expect(mapperVao->GetAttributeBuffer("vertexMC") == mapper.GetVertexBuffer(),
    "mapper VAO should bind mapper vertex buffer");
  expect(mapperVao->GetAttributeComponents("vertexMC") == 3,
    "mapper VAO should bind xyz components");

  return 0;
}
