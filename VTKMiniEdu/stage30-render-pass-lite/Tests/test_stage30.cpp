#include "vtkActor.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkRenderPass.h"
#include "vtkRenderer.h"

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

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkRenderPass pass;
  expect(pass.GetRenderCount() == 0, "new render pass should not have rendered");
  expect(pass.GetLastActorCount() == 0, "new render pass should have no actor count");

  renderer.SetRenderPass(&pass);
  renderer.Render();

  expect(renderer.GetRenderPass() == &pass, "renderer should store render pass");
  expect(pass.GetRenderCount() == 1, "renderer should delegate Render to pass");
  expect(pass.GetLastActorCount() == 1, "pass should see renderer actors");
  expect(mapper.GetDrawCallCount() == 1, "pass should render actor mapper");

  renderer.SetRenderPass(0);
  renderer.Render();
  expect(pass.GetRenderCount() == 1, "direct renderer path should not call pass after clearing it");
  expect(mapper.GetDrawCallCount() == 2, "direct renderer path should still render actors");

  return 0;
}
