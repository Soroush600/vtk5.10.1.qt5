#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkSceneDescription.h"

#include <cmath>
#include <iostream>
#include <string>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

static bool NearlyEqual(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}

static bool SameVec3(const vtkVec3& a, const vtkVec3& b)
{
  return NearlyEqual(a.x, b.x) && NearlyEqual(a.y, b.y) && NearlyEqual(a.z, b.z);
}

int main()
{
  vtkActor actor;
  actor.GetProperty()->SetColor(0.2, 0.4, 0.8);
  actor.GetTransform()->Translate(1.0, 2.0, 3.0);

  vtkCamera camera;
  camera.SetPosition(4.0, 5.0, 6.0);
  camera.SetFocalPoint(0.5, 0.25, 0.0);
  camera.SetViewUp(0.0, 1.0, 0.0);
  camera.SetViewAngle(44.0);
  camera.SetParallelProjection(true);
  camera.SetParallelScale(7.5);
  camera.SetClippingRange(0.3, 120.0);

  vtkSceneDescription scene;
  scene.SetDataFileName("models/heart.obj");
  scene.CaptureFrom(&actor, &camera);

  const char* sceneFile = "stage98_scene.txt";
  int failed = 0;
  failed |= Expect(scene.Save(sceneFile), "scene should save to text file");

  vtkSceneDescription loaded;
  failed |= Expect(loaded.Load(sceneFile), "scene should load from text file");
  failed |= Expect(loaded.GetDataFileName() == std::string("models/heart.obj"), "loaded scene should keep data file name");

  vtkActor restoredActor;
  vtkCamera restoredCamera;
  loaded.ApplyTo(&restoredActor, &restoredCamera);

  failed |= Expect(SameVec3(restoredActor.GetProperty()->GetColor(), vtkMakeVec3(0.2, 0.4, 0.8)), "scene should restore actor color");
  failed |= Expect(SameVec3(restoredActor.GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0)), vtkMakeVec3(1.0, 2.0, 3.0)), "scene should restore actor translation");
  failed |= Expect(SameVec3(restoredCamera.GetPosition(), vtkMakeVec3(4.0, 5.0, 6.0)), "scene should restore camera position");
  failed |= Expect(SameVec3(restoredCamera.GetFocalPoint(), vtkMakeVec3(0.5, 0.25, 0.0)), "scene should restore camera focal point");
  failed |= Expect(SameVec3(restoredCamera.GetViewUp(), vtkMakeVec3(0.0, 1.0, 0.0)), "scene should restore camera view up");
  failed |= Expect(NearlyEqual(restoredCamera.GetViewAngle(), 44.0), "scene should restore camera view angle");
  failed |= Expect(restoredCamera.GetParallelProjection(), "scene should restore parallel projection flag");
  failed |= Expect(NearlyEqual(restoredCamera.GetParallelScale(), 7.5), "scene should restore parallel scale");

  double nearPlane = 0.0;
  double farPlane = 0.0;
  restoredCamera.GetClippingRange(nearPlane, farPlane);
  failed |= Expect(NearlyEqual(nearPlane, 0.3), "scene should restore near clipping plane");
  failed |= Expect(NearlyEqual(farPlane, 120.0), "scene should restore far clipping plane");

  vtkSceneDescription missing;
  failed |= Expect(!missing.Load("missing_stage98_scene.txt"), "missing scene file should fail to load");

  return failed;
}
