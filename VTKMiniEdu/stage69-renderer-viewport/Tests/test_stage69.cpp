#include "vtkRenderWindow.h"
#include "vtkRenderer.h"
#include "vtkWin32OpenGLRenderWindow.h"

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

int main()
{
  vtkRenderer leftRenderer;
  vtkRenderer rightRenderer;
  leftRenderer.SetViewport(0.0, 0.0, 0.5, 1.0);
  rightRenderer.SetViewport(0.5, 0.0, 1.0, 1.0);

  double viewport[4] = { 0.0, 0.0, 0.0, 0.0 };
  rightRenderer.GetViewport(viewport);
  if (viewport[0] != 0.5 || viewport[1] != 0.0 || viewport[2] != 1.0 || viewport[3] != 1.0)
  {
    return Fail("renderer should store normalized viewport coordinates");
  }

  vtkRenderWindow* window = vtkRenderWindow::New();
  window->AddRenderer(&rightRenderer);
  window->AddRenderer(&leftRenderer);
  window->SetSizeForTesting(800, 600);
  window->Render();

  if (leftRenderer.GetLastViewportX() != 0 ||
      leftRenderer.GetLastViewportY() != 0 ||
      leftRenderer.GetLastViewportWidth() != 400 ||
      leftRenderer.GetLastViewportHeight() != 600)
  {
    window->Delete();
    return Fail("left renderer should occupy the left half of the window");
  }
  if (rightRenderer.GetLastViewportX() != 400 ||
      rightRenderer.GetLastViewportWidth() != 400)
  {
    window->Delete();
    return Fail("right renderer should occupy the right half of the window");
  }

  window->Delete();
  return 0;
}
