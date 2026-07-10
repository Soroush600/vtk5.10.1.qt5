#include "vtkActor.h"
#include "vtkProp.h"
#include "vtkPropCollection.h"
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
}

int main()
{
  vtkActor first;
  vtkActor second;

  vtkPropCollection collection;
  collection.AddItem(&first);
  collection.AddItem(&second);

  if (collection.GetNumberOfItems() != 2)
  {
    return Fail("prop collection should store added props");
  }
  vtkProp* firstProp = collection.GetItemAsObject(0);
  if (firstProp != &first || !firstProp->IsA("vtkActor"))
  {
    return Fail("prop collection should return props by index");
  }
  if (collection.GetItemAsObject(-1) || collection.GetItemAsObject(2))
  {
    return Fail("prop collection should return null for invalid indices");
  }

  vtkRenderer renderer;
  renderer.AddActor(&first);
  renderer.AddActor(&second);

  if (renderer.GetViewProps()->GetNumberOfItems() != 2)
  {
    return Fail("renderer AddActor should also populate view props");
  }
  if (renderer.GetViewProps()->GetItemAsObject(1) != &second)
  {
    return Fail("renderer view props should preserve insertion order");
  }

  return 0;
}
