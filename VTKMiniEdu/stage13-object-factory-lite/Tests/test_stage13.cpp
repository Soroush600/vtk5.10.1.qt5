#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkRenderer.h"
#include "vtkRenderWindow.h"
#include "vtkWin32OpenGLRenderWindow.h"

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
  vtkRenderWindow* window = vtkRenderWindow::New();
  expect(window != 0, "vtkRenderWindow::New should create a window");
  expect(window->GetReferenceCount() == 1, "created render window should be a vtk object");
  expect(window->IsA("vtkRenderWindow"), "window should report base class type");
  expect(window->IsA("vtkWin32OpenGLRenderWindow"), "factory should create Win32 OpenGL window");

  vtkWin32OpenGLRenderWindow* win32Window =
    dynamic_cast<vtkWin32OpenGLRenderWindow*>(window);
  expect(win32Window != 0, "factory result should be castable to concrete implementation");

  vtkRenderer renderer;
  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);
  window->AddRenderer(&renderer);
  window->SetInteractorStyle(&style);

  window->Delete();
  return 0;
}
