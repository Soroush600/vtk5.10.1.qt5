#include "vtkMiniApplication.h"
#include "vtkSceneDescription.h"

#include <cmath>
#include <iostream>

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
  int failed = 0;

  const char* argv[] = {
    "stage99_tests",
    "--input", "mesh.obj",
    "--size", "1024x768",
    "--title", "Command Line Viewer",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(8, const_cast<char**>(argv)), "command line should parse valid options");
  failed |= Expect(app.GetInputFileName() == "mesh.obj", "input option should configure input file");
  failed |= Expect(app.GetWindowWidth() == 1024 && app.GetWindowHeight() == 768, "size option should configure window size");
  failed |= Expect(app.GetWindowTitle() == "Command Line Viewer", "title option should configure window title");
  failed |= Expect(app.GetDebugEnabled(), "debug option should enable debug logging flag");

  vtkSceneDescription scene;
  vtkActor actor;
  vtkCamera camera;
  actor.GetProperty()->SetColor(0.1, 0.2, 0.3);
  actor.GetTransform()->Translate(3.0, 4.0, 5.0);
  camera.SetPosition(7.0, 8.0, 9.0);
  scene.SetDataFileName("from_scene.poly");
  scene.CaptureFrom(&actor, &camera);
  failed |= Expect(scene.Save("stage99_scene.txt"), "test scene should save");

  const char* sceneArgv[] = {
    "stage99_tests",
    "--scene", "stage99_scene.txt"
  };
  vtkMiniApplication sceneApp;
  failed |= Expect(sceneApp.ParseCommandLine(3, const_cast<char**>(sceneArgv)), "scene command line should parse");
  failed |= Expect(sceneApp.GetSceneFileName() == "stage99_scene.txt", "scene option should configure scene file");
  failed |= Expect(sceneApp.ApplySceneFile(), "application should apply scene file");
  failed |= Expect(sceneApp.GetInputFileName() == "from_scene.poly", "scene should configure referenced data file");
  failed |= Expect(SameVec3(sceneApp.GetViewer()->GetActor()->GetProperty()->GetColor(), vtkMakeVec3(0.1, 0.2, 0.3)), "scene should apply actor color to viewer");
  failed |= Expect(SameVec3(sceneApp.GetViewer()->GetActor()->GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0)), vtkMakeVec3(3.0, 4.0, 5.0)), "scene should apply actor transform to viewer");
  failed |= Expect(SameVec3(sceneApp.GetViewer()->GetRenderer()->GetActiveCamera()->GetPosition(), vtkMakeVec3(7.0, 8.0, 9.0)), "scene should apply camera to viewer");

  const char* badArgv[] = {
    "stage99_tests",
    "--unknown"
  };
  vtkMiniApplication badApp;
  failed |= Expect(!badApp.ParseCommandLine(2, const_cast<char**>(badArgv)), "unknown option should fail parsing");

  return failed;
}
