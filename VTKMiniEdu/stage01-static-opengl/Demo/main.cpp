#include "vtkActor.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderer.h"
#include "vtkSphereSource.h"
#include "vtkWin32OpenGLRenderWindow.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
  vtkSphereSource sphere;
  sphere.SetRadius(1.4);
  sphere.SetThetaResolution(32);
  sphere.SetPhiResolution(16);
  sphere.Update();

  vtkPolyDataMapper mapper;
  mapper.SetInputData(sphere.GetOutput());

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkWin32OpenGLRenderWindow window;
  window.AddRenderer(&renderer);
  if (!window.Create(900, 700, "MiniVTK Stage 1 - Static OpenGL"))
  {
    return 1;
  }
  window.Render();
  return window.Start();
}

