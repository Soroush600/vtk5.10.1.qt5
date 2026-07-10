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
  vtkRenderer baseRenderer;
  vtkRenderer overlayRenderer;
  baseRenderer.SetLayer(0);
  overlayRenderer.SetLayer(2);

  vtkRenderWindow* window = vtkRenderWindow::New();
  window->AddRenderer(&overlayRenderer);
  window->AddRenderer(&baseRenderer);

  if (window->GetNumberOfRenderers() != 2)
  {
    window->Delete();
    return Fail("render window should store multiple renderers");
  }
  if (window->GetRenderer(0) != &overlayRenderer || window->GetRenderer(1) != &baseRenderer)
  {
    window->Delete();
    return Fail("render window should preserve insertion order in renderer list");
  }

  window->Render();

  if (baseRenderer.GetLastRenderOrder() != 0 || overlayRenderer.GetLastRenderOrder() != 1)
  {
    window->Delete();
    return Fail("render window should render lower layer renderer before higher layer renderer");
  }
  if (baseRenderer.GetLayer() != 0 || overlayRenderer.GetLayer() != 2)
  {
    window->Delete();
    return Fail("renderer should store layer values");
  }

  window->Delete();
  return 0;
}
