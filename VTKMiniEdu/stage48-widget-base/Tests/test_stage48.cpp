#include "vtkInteractorEventRouter.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkRenderer.h"
#include "vtkWidget.h"

#include <cmath>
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
  vtkRenderer renderer;
  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);

  vtkWidget widget;
  widget.SetEnabled(true);
  widget.SetConsumeEvents(true);

  vtkInteractorEventRouter router;
  router.SetInteractorStyle(&style);
  router.SetWidget(&widget);

  const vtkVec3 startPosition = renderer.GetActiveCamera()->GetPosition();
  router.RouteMouseButton(vtkInteractorEventRouter::LeftButtonPress, 10, 10);
  router.RouteMouseMove(80, 40);
  router.RouteMouseButton(vtkInteractorEventRouter::LeftButtonRelease, 80, 40);
  const vtkVec3 endPosition = renderer.GetActiveCamera()->GetPosition();

  if (widget.GetHandledEventCount() != 3)
  {
    return Fail("enabled widget should receive routed mouse events first");
  }
  if (std::fabs(endPosition.x - startPosition.x) > 1e-9 ||
      std::fabs(endPosition.y - startPosition.y) > 1e-9 ||
      std::fabs(endPosition.z - startPosition.z) > 1e-9)
  {
    return Fail("consumed widget events should not reach the interactor style");
  }

  widget.SetEnabled(false);
  router.RouteMouseButton(vtkInteractorEventRouter::LeftButtonPress, 10, 10);
  router.RouteMouseMove(80, 40);

  if (widget.GetHandledEventCount() != 3)
  {
    return Fail("disabled widget should not handle events");
  }

  return 0;
}
