#include "vtkNew.h"
#include "vtkObject.h"
#include "vtkSmartPointer.h"
#include "vtkPolyDataMapper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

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
}

int main()
{
  vtkSmartPointer<vtkObject> object = vtkSmartPointer<vtkObject>::Take(vtkObject::New());
  expect(object.GetPointer() != 0, "smart pointer should hold object");
  expect(object->GetReferenceCount() == 1, "take should not add an extra reference");

  {
    vtkSmartPointer<vtkObject> copy = object;
    expect(object->GetReferenceCount() == 2, "copy should register object");
  }
  expect(object->GetReferenceCount() == 1, "copy destruction should unregister object");

  vtkSmartPointer<vtkObject> assigned;
  assigned = object;
  expect(object->GetReferenceCount() == 2, "assignment should register object");
  assigned = vtkSmartPointer<vtkObject>();
  expect(object->GetReferenceCount() == 1, "assigning null should unregister old object");

  vtkNew<vtkSphereSource> sphere;
  expect(sphere.GetPointer() != 0, "vtkNew should allocate object");
  expect(sphere->GetReferenceCount() == 1, "vtkNew should own one reference");
  sphere->SetThetaResolution(8);
  sphere->SetPhiResolution(4);

  vtkNew<vtkPolyDataNormals> normals;
  normals->SetInputConnection(sphere->GetOutputPort());

  vtkPolyDataMapper mapper;
  mapper.SetInputConnection(normals->GetOutputPort());
  mapper.Update();
  expect(sphere->GetExecuteCount() == 1, "vtkNew source should work in pipeline");
  expect(normals->GetExecuteCount() == 1, "vtkNew filter should work in pipeline");

  return 0;
}
