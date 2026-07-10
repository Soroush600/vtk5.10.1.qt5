#include "vtkActor.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPicker.h"
#include "vtkPolyData.h"
#include "vtkRenderer.h"

#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}

void BuildTriangle(vtkPolyData& polyData)
{
  const int p0 = polyData.AddPoint(-0.5, 0.0, 0.0);
  const int p1 = polyData.AddPoint(0.5, 0.0, 0.0);
  const int p2 = polyData.AddPoint(0.0, 1.0, 0.0);
  polyData.AddTriangle(p0, p1, p2);
}
}

int main()
{
  vtkPolyData polyData;
  BuildTriangle(polyData);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);

  vtkActor actor;
  actor.SetMapper(&mapper);

  if (!actor.GetVisibility() || !actor.GetPickable() || !actor.GetDragable())
  {
    return Fail("actor visibility, pickable and dragable should default to enabled");
  }

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  actor.SetVisibility(false);
  if (renderer.ComputeVisiblePropBounds().IsValid())
  {
    return Fail("invisible actor should not contribute to visible prop bounds");
  }
  renderer.RenderActors();
  if (actor.GetRenderCount() != 0)
  {
    return Fail("invisible actor should not render");
  }

  actor.SetVisibility(true);
  actor.SetPickable(false);
  vtkPicker picker;
  if (picker.PickRay(vtkMakeVec3(0.0, 0.5, 3.0), vtkMakeVec3(0.0, 0.0, -1.0), &renderer))
  {
    return Fail("non-pickable actor should not be picked");
  }

  actor.SetPickable(true);
  actor.SetDragable(false);
  if (actor.GetDragable())
  {
    return Fail("dragable flag should store disabled state");
  }

  return 0;
}
