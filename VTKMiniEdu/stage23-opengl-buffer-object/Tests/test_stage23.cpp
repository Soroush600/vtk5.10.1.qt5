#include "vtkOpenGLBufferObject.h"
#include "vtkOpenGLPolyDataMapper.h"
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
  expect(vertexBuffer.GetNumberOfTuples() == 0, "new buffer should be empty");
  expect(vertexBuffer.GetUploadCount() == 0, "new buffer should not upload");

  const double first[] = {
    0.0, 0.0, 0.0,
    1.0, 0.0, 0.0,
    0.0, 1.0, 0.0
  };
  vertexBuffer.Upload(first, 3, 3);
  expect(vertexBuffer.GetNumberOfComponents() == 3, "buffer should store component count");
  expect(vertexBuffer.GetNumberOfTuples() == 3, "buffer should store tuple count");
  expect(vertexBuffer.GetValue(3) == 1.0, "buffer should copy uploaded values");
  expect(vertexBuffer.GetUploadCount() == 1, "first upload should count");

  vertexBuffer.Upload(first, 3, 3);
  expect(vertexBuffer.GetUploadCount() == 1, "same data should not upload twice");

  const double second[] = {
    0.0, 0.0, 0.0,
    2.0, 0.0, 0.0,
    0.0, 1.0, 0.0
  };
  vertexBuffer.Upload(second, 3, 3);
  expect(vertexBuffer.GetValue(3) == 2.0, "changed data should replace buffer values");
  expect(vertexBuffer.GetUploadCount() == 2, "changed data should upload again");

  vertexBuffer.Release();
  expect(vertexBuffer.GetNumberOfTuples() == 0, "release should clear tuple count");
  expect(vertexBuffer.GetNumberOfComponents() == 0, "release should clear component count");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.BuildBufferObjects();

  vtkOpenGLBufferObject* mapperVertexBuffer = mapper.GetVertexBuffer();
  expect(mapperVertexBuffer->GetNumberOfComponents() == 3, "mapper vertex buffer should store xyz");
  expect(mapperVertexBuffer->GetNumberOfTuples() == 3, "mapper vertex buffer should store triangle vertices");
  expect(mapperVertexBuffer->GetValue(3) == 1.0, "mapper vertex buffer should copy point coordinates");
  expect(mapperVertexBuffer->GetUploadCount() == 1, "mapper should upload vertex data once");

  mapper.BuildBufferObjects();
  expect(mapperVertexBuffer->GetUploadCount() == 1, "same polydata should not reupload vertex buffer");

  return 0;
}
