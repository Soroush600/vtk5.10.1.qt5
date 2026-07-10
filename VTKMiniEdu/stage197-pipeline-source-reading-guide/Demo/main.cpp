#include "vtkMiniApplication.h"
#include "vtkLight.h"
#include "vtkMiniViewer.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
  vtkMiniViewer viewer;

  vtkSphereSource sphere;
  sphere.SetRadius(1.4);
  sphere.SetThetaResolution(32);
  sphere.SetPhiResolution(16);

  vtkPolyDataNormals normals;
  normals.SetInputConnection(sphere.GetOutputPort());

  viewer.GetMapper()->SetInputConnection(normals.GetOutputPort());
  viewer.GetActor()->GetProperty()->SetColor(0.20, 0.65, 1.0);
  viewer.GetActor()->SetHighlightColor(1.0, 0.85, 0.15);

  vtkLight keyLight;
  keyLight.SetPosition(3.0, -4.0, 5.0);
  keyLight.SetColor(1.0, 0.96, 0.88);
  keyLight.SetIntensity(1.0);
  viewer.GetRenderer()->AddLight(&keyLight);
  viewer.GetRenderer()->ResetCamera();

  vtkMiniApplication app;
  app.SetWindowTitle("MiniVTK Stage 197 - Pipeline Source Reading Guide");
  app.SetWindowSize(900, 700);

  if (!viewer.Create(app.GetWindowWidth(), app.GetWindowHeight(), app.GetWindowTitle().c_str()))
  {
    return 1;
  }

  viewer.Render();
  return viewer.Start();
}
