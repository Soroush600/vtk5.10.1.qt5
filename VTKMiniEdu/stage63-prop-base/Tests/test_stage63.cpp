#include "vtkActor.h"
#include "vtkProp.h"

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
  vtkActor actor;
  vtkProp* prop = &actor;

  if (!prop->IsA("vtkProp"))
  {
    return Fail("actor should be usable through vtkProp base type");
  }
  if (!actor.IsA("vtkActor"))
  {
    return Fail("actor should keep its concrete type identity");
  }
  if (prop->GetRenderCount() != 0)
  {
    return Fail("new prop should not report any renders");
  }

  prop->Render();
  if (prop->GetRenderCount() != 1)
  {
    return Fail("rendering through vtkProp should update the common render counter");
  }

  return 0;
}
