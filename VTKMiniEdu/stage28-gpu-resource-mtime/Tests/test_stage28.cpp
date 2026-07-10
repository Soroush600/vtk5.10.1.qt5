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
  vtkPolyData mesh;
  const unsigned long initialMTime = mesh.GetMTime();
  mesh.AddPoint(0.0, 0.0, 0.0);
  expect(mesh.GetMTime() > initialMTime, "AddPoint should modify polydata MTime");
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  expect(mapper.GetBufferBuildTime() == 0, "new mapper should not have built buffers");

  mapper.BuildBufferObjects();
  const unsigned long firstBuildTime = mapper.GetBufferBuildTime();
  expect(firstBuildTime >= mesh.GetMTime(), "buffer build time should cover input MTime");
  expect(mapper.GetVertexBuffer()->GetUploadCount() == 1, "first build should upload vertices");

  mapper.BuildBufferObjects();
  expect(mapper.GetBufferBuildTime() == firstBuildTime, "unchanged input should not rebuild buffers");
  expect(mapper.GetVertexBuffer()->GetUploadCount() == 1, "unchanged input should not reupload vertices");

  mesh.AddPoint(0.0, 0.0, 1.0);
  mesh.AddTriangle(0, 2, 3);
  mapper.BuildBufferObjects();
  expect(mapper.GetBufferBuildTime() > firstBuildTime, "modified input should rebuild buffers");
  expect(mapper.GetVertexBuffer()->GetUploadCount() == 2, "modified input should reupload vertices");

  return 0;
}
