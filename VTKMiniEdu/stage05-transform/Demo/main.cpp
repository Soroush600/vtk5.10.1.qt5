#include "vtkActor.h"
#include "vtkInteractorStyleTrackballCamera.h"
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

  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);

  vtkWin32OpenGLRenderWindow window;
  window.AddRenderer(&renderer);
  window.SetInteractorStyle(&style);
  actor.GetProperty()->SetColor(0.20, 0.70, 0.95);
  actor.GetTransform()->RotateZ(25.0);
  actor.GetTransform()->Translate(0.75, 0.0, 0.0);

  if (!window.Create(900, 700, "MiniVTK Stage 5 - Transform"))
  {
    return 1;
  }
  window.Render();
  return window.Start();
}
