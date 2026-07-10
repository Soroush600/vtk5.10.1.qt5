#include "vtkBoxWidget.h"
#include "vtkInteractorEventRouter.h"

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
  vtkBoxWidget widget;
  widget.SetEnabled(true);
  widget.SetConsumeEvents(true);
  widget.SetBounds(-1.0, 1.0, -2.0, 2.0, -3.0, 3.0);

  if (!widget.GetBounds().IsValid())
  {
    return Fail("box widget should store valid bounds");
  }

  widget.HandleEvent(vtkInteractorEventRouter::LeftButtonPress, 10, 20);
  widget.HandleEvent(vtkInteractorEventRouter::MouseMove, 30, 15);
  widget.HandleEvent(vtkInteractorEventRouter::LeftButtonRelease, 30, 15);

  vtkVec3 translation = widget.GetTranslation();
  if (std::fabs(translation.x - 20.0) > 1e-9 ||
      std::fabs(translation.y - -5.0) > 1e-9 ||
      std::fabs(translation.z - 0.0) > 1e-9)
  {
    return Fail("box widget should accumulate display drag translation");
  }
  if (widget.GetDragging())
  {
    return Fail("box widget should stop dragging on button release");
  }

  return 0;
}
