#include "vtkAxesActor.h"
#include "vtkOrientationMarkerWidget.h"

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
  vtkAxesActor axes;
  vtkOrientationMarkerWidget marker;
  marker.SetOrientationMarker(&axes);
  marker.SetEnabled(true);
  marker.SetViewport(0.70, 0.05, 0.95, 0.30);

  if (marker.GetOrientationMarker() != &axes)
  {
    return Fail("orientation marker widget should keep its marker actor");
  }
  if (!marker.GetEnabled())
  {
    return Fail("orientation marker widget should expose enabled state");
  }

  vtkViewportRect rect = marker.GetViewportPixels(1000, 800);
  if (rect.XMin != 700 || rect.YMin != 40 || rect.XMax != 950 || rect.YMax != 240)
  {
    return Fail("orientation marker widget should convert normalized viewport to pixels");
  }

  marker.SetViewport(-1.0, -1.0, 2.0, 2.0);
  rect = marker.GetViewportPixels(1000, 800);
  if (rect.XMin != 0 || rect.YMin != 0 || rect.XMax != 1000 || rect.YMax != 800)
  {
    return Fail("orientation marker widget should clamp viewport to render window");
  }

  return 0;
}
