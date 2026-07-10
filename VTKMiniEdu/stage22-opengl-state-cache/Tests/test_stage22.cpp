#include "vtkOpenGLState.h"
#include "vtkProperty.h"
#include "vtkTypes.h"

#include <cmath>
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

bool nearEnough(double a, double b)
{
  return std::fabs(a - b) < 1e-6;
}
}

int main()
{
  vtkOpenGLState state;
  expect(state.GetApplyCount() == 0, "new state should not have applied anything");

  vtkProperty first;
  first.SetColor(1.0, 0.0, 0.0);
  first.SetRepresentationToWireframe();
  first.SetLineWidth(2.0);
  first.SetPointSize(4.0);

  state.ApplyProperty(&first);
  expect(state.GetApplyCount() == 1, "first property should update cached state");
  expect(state.GetPolygonMode() == vtkProperty::Wireframe, "polygon mode should come from property");
  expect(nearEnough(state.GetLineWidth(), 2.0), "line width should be cached");
  expect(nearEnough(state.GetPointSize(), 4.0), "point size should be cached");
  expect(nearEnough(state.GetColor().x, 1.0), "color should be cached");

  state.ApplyProperty(&first);
  expect(state.GetApplyCount() == 1, "same property should not reapply OpenGL state");

  vtkProperty second;
  second.SetColor(0.0, 1.0, 0.0);
  second.SetRepresentationToSurface();
  second.SetLineWidth(2.0);
  second.SetPointSize(4.0);

  state.ApplyProperty(&second);
  expect(state.GetApplyCount() == 2, "changed property should update cached state");
  expect(state.GetPolygonMode() == vtkProperty::Surface, "changed polygon mode should be cached");
  expect(nearEnough(state.GetColor().y, 1.0), "changed color should be cached");

  state.Reset();
  expect(state.GetApplyCount() == 0, "reset should clear apply count for a new frame");
  state.ApplyProperty(&second);
  expect(state.GetApplyCount() == 1, "reset should force the next property application");

  return 0;
}
