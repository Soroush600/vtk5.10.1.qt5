#include "vtkMiniViewer.h"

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
  vtkMiniViewer viewer;
  if (!viewer.GetRenderer() || !viewer.GetOverlayRenderer())
  {
    return Fail("mini viewer should expose main and overlay renderers");
  }
  if (viewer.GetRenderWindow()->GetNumberOfRenderers() != 2)
  {
    return Fail("mini viewer render window should contain two renderers");
  }
  if (viewer.GetRenderer()->GetLayer() != 0 || viewer.GetOverlayRenderer()->GetLayer() != 1)
  {
    return Fail("mini viewer should configure overlay renderer above the main renderer");
  }

  double overlayViewport[4];
  viewer.GetOverlayRenderer()->GetViewport(overlayViewport);
  if (overlayViewport[0] != 0.75 || overlayViewport[1] != 0.75 ||
      overlayViewport[2] != 1.0 || overlayViewport[3] != 1.0)
  {
    return Fail("overlay renderer should use the top-right viewport");
  }

  viewer.GetRenderWindow()->SetSizeForTesting(800, 600);
  viewer.Render();
  if (viewer.GetRenderer()->GetLastRenderOrder() != 0 ||
      viewer.GetOverlayRenderer()->GetLastRenderOrder() != 1)
  {
    return Fail("mini viewer should render the main renderer before the overlay renderer");
  }
  if (viewer.GetOverlayRenderer()->GetLastViewportX() != 600 ||
      viewer.GetOverlayRenderer()->GetLastViewportY() != 450 ||
      viewer.GetOverlayRenderer()->GetLastViewportWidth() != 200 ||
      viewer.GetOverlayRenderer()->GetLastViewportHeight() != 150)
  {
    return Fail("overlay renderer should be mapped to the top-right quarter viewport");
  }

  return 0;
}
