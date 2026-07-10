#include "vtkMiniApplication.h"

#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main(int argc, char** argv)
{
  if (argc < 2)
  {
    return Fail("missing viewer test data path");
  }

  vtkMiniApplication app;
  app.SetWindowTitle("MiniVTK Test App");
  app.SetWindowSize(640, 480);
  app.SetInputFileName(argv[1]);

  if (app.GetWindowWidth() != 640 || app.GetWindowHeight() != 480)
  {
    return Fail("mini application should store window size");
  }
  if (app.GetWindowTitle() != std::string("MiniVTK Test App"))
  {
    return Fail("mini application should store window title");
  }

  if (!app.Load())
  {
    return Fail("mini application should load configured input file");
  }
  if (!app.GetViewer()->GetMapper()->GetInput() ||
      app.GetViewer()->GetMapper()->GetInput()->GetNumberOfTriangles() != 1)
  {
    return Fail("mini application should expose loaded viewer data");
  }
  if (app.GetLogger()->GetNumberOfEntries("Application") < 2)
  {
    return Fail("mini application should log configuration and load events");
  }

  return 0;
}
