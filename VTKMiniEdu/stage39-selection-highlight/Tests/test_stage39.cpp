#include "vtkActor.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPicker.h"
#include "vtkPolyData.h"
#include "vtkRenderer.h"

#include <cmath>
#include <iostream>
#include <string>

namespace
{
bool AlmostEqual(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}

int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkPolyData polyData;
  const int p0 = polyData.AddPoint(-0.5, 0.0, -0.5);
  const int p1 = polyData.AddPoint(0.5, 0.0, -0.5);
  const int p2 = polyData.AddPoint(0.0, 0.0, 0.5);
  polyData.AddTriangle(p0, p1, p2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);

  vtkActor actor;
  actor.SetMapper(&mapper);
  actor.GetProperty()->SetColor(0.2, 0.3, 0.4);
  actor.SetHighlightColor(1.0, 0.8, 0.1);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkPicker picker;
  if (!picker.PickRay(vtkMakeVec3(0.0, -5.0, 0.0), vtkMakeVec3(0.0, 1.0, 0.0), &renderer))
  {
    return Fail("picker should hit the actor");
  }

  renderer.SetSelectedActor(picker.GetActor());
  if (renderer.GetSelectedActor() != &actor)
  {
    return Fail("renderer did not store selected actor");
  }

  if (!actor.GetSelected())
  {
    return Fail("selected actor should enter selected state");
  }

  vtkProperty* activeProperty = actor.GetActiveProperty();
  const vtkVec3 color = activeProperty->GetColor();
  if (!AlmostEqual(color.x, 1.0) ||
      !AlmostEqual(color.y, 0.8) ||
      !AlmostEqual(color.z, 0.1))
  {
    return Fail("selected actor should expose highlight color through active property");
  }

  renderer.ClearSelection();
  if (renderer.GetSelectedActor() != 0 || actor.GetSelected())
  {
    return Fail("ClearSelection should clear renderer and actor selection state");
  }

  const vtkVec3 normalColor = actor.GetActiveProperty()->GetColor();
  if (!AlmostEqual(normalColor.x, 0.2) ||
      !AlmostEqual(normalColor.y, 0.3) ||
      !AlmostEqual(normalColor.z, 0.4))
  {
    return Fail("unselected actor should expose its normal property");
  }

  return 0;
}
