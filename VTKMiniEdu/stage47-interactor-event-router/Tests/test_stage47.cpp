#include "vtkInteractorEventRouter.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkRenderer.h"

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

  vtkInteractorEventRouter router;
  router.SetInteractorStyle(&style);

  const double startDistance = renderer.GetActiveCamera()->GetDistance();
  router.RouteMouseWheel(1);
  if (!(renderer.GetActiveCamera()->GetDistance() < startDistance))
  {
    return Fail("event router should dispatch positive wheel events to dolly in");
  }

  vtkVec3 startPosition = renderer.GetActiveCamera()->GetPosition();
  router.RouteMouseButton(vtkInteractorEventRouter::LeftButtonPress, 100, 100);
  router.RouteMouseMove(140, 110);
  router.RouteMouseButton(vtkInteractorEventRouter::LeftButtonRelease, 140, 110);
  vtkVec3 endPosition = renderer.GetActiveCamera()->GetPosition();

  if (std::fabs(endPosition.x - startPosition.x) < 1e-9 &&
      std::fabs(endPosition.y - startPosition.y) < 1e-9 &&
      std::fabs(endPosition.z - startPosition.z) < 1e-9)
  {
    return Fail("event router should dispatch drag events to the interactor style");
  }

  if (router.GetLastEventType() != vtkInteractorEventRouter::LeftButtonRelease)
  {
    return Fail("event router should remember the last routed event type");
  }

  return 0;
}
