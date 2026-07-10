#include "vtkDataObject.h"
#include "vtkPolyData.h"

#include <iostream>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  vtkPolyData polyData;
  vtkDataObject* dataObject = &polyData;

  int failed = 0;
  failed |= Expect(dataObject->IsA("vtkDataObject"), "vtkPolyData should be a vtkDataObject");
  failed |= Expect(dataObject->IsA("vtkObject"), "vtkDataObject should still be a vtkObject");
  failed |= Expect(dataObject->GetDataObjectType() == VTK_POLY_DATA, "vtkPolyData should report VTK_POLY_DATA type");
  failed |= Expect(vtkDataObject::SafeDownCast(&polyData) == dataObject, "SafeDownCast should accept data objects");
  failed |= Expect(vtkDataObject::SafeDownCast(0) == 0, "SafeDownCast should accept null");

  return failed;
}
