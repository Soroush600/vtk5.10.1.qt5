#include "vtkActor.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkLight.h"
#include "vtkPolyDataNormals.h"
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

  vtkPolyDataNormals normals;
  normals.SetInputData(sphere.GetOutput());
  normals.Update();

  vtkPolyDataMapper leftMapper;
  vtkPolyDataMapper centerMapper;
  vtkPolyDataMapper rightMapper;
  leftMapper.SetInputData(normals.GetOutput());
  centerMapper.SetInputData(normals.GetOutput());
  rightMapper.SetInputData(normals.GetOutput());

  vtkActor leftActor;
  vtkActor centerActor;
  vtkActor rightActor;
  leftActor.SetMapper(&leftMapper);
  centerActor.SetMapper(&centerMapper);
  rightActor.SetMapper(&rightMapper);

  leftActor.GetProperty()->SetColor(1.0, 0.25, 0.20);
  centerActor.GetProperty()->SetColor(0.20, 0.80, 0.35);
  rightActor.GetProperty()->SetColor(0.20, 0.45, 1.0);

  leftActor.GetTransform()->Translate(-2.25, 0.0, 0.0);
  centerActor.GetTransform()->Scale(0.75, 0.75, 0.75);
  rightActor.GetTransform()->Translate(2.25, 0.0, 0.0);

  vtkRenderer renderer;
  renderer.AddActor(&leftActor);
  renderer.AddActor(&centerActor);
  renderer.AddActor(&rightActor);

  vtkLight keyLight;
  keyLight.SetPosition(3.0, -4.0, 5.0);
  keyLight.SetColor(1.0, 0.96, 0.88);
  keyLight.SetIntensity(1.0);
  renderer.AddLight(&keyLight);

  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);

  vtkWin32OpenGLRenderWindow window;
  window.AddRenderer(&renderer);
  window.SetInteractorStyle(&style);

  if (!window.Create(900, 700, "MiniVTK Stage 8 - PolyData Normals"))
  {
    return 1;
  }
  window.Render();
  return window.Start();
}
