#include "vtkActor.h"
#include "vtkMapper.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkPolyDataMapper.h"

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
  mesh.AddPoint(-1.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  vtkPolyDataMapper* polyDataMapper = &mapper;
  vtkMapper* genericMapper = &mapper;

  expect(genericMapper->IsA("vtkMapper"), "OpenGL mapper should inherit vtkMapper");
  expect(genericMapper->IsA("vtkPolyDataMapper"), "OpenGL mapper should inherit vtkPolyDataMapper");
  expect(genericMapper->IsA("vtkOpenGLPolyDataMapper"), "OpenGL mapper should report concrete type");

  polyDataMapper->SetInputData(&mesh);
  polyDataMapper->Update();
  expect(polyDataMapper->GetInput() == &mesh, "polydata mapper should keep input data");

  vtkActor actor;
  actor.SetMapper(polyDataMapper);
  expect(actor.GetMapper() == polyDataMapper, "actor should store mapper through base type");
  expect(actor.GetBounds().IsValid(), "actor bounds should still work through mapper abstraction");

  return 0;
}
