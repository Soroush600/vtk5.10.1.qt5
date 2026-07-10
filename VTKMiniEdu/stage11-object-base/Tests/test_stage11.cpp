#include "vtkObject.h"
#include "vtkObjectBase.h"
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
  vtkObjectBase* base = vtkObjectBase::New();
  expect(base->GetReferenceCount() == 1, "new object base should start with one reference");
  base->Register();
  expect(base->GetReferenceCount() == 2, "register should increase reference count");
  base->UnRegister();
  expect(base->GetReferenceCount() == 1, "unregister should decrease reference count");
  base->Delete();

  vtkObject* object = vtkObject::New();
  const unsigned long startMTime = object->GetMTime();
  object->Modified();
  expect(object->GetMTime() > startMTime, "vtkObject Modified should advance mtime");
  object->Delete();

  vtkSphereSource* sphere = vtkSphereSource::New();
  expect(sphere->GetReferenceCount() == 1, "sphere source should be a vtk object");
  sphere->SetThetaResolution(8);
  sphere->SetPhiResolution(4);

  vtkPolyDataNormals* normals = vtkPolyDataNormals::New();
  normals->SetInputConnection(sphere->GetOutputPort());

  vtkPolyDataMapper mapper;
  mapper.SetInputConnection(normals->GetOutputPort());
  mapper.Update();
  expect(sphere->GetExecuteCount() == 1, "pipeline source should still execute");
  expect(normals->GetExecuteCount() == 1, "pipeline filter should still execute");

  normals->Delete();
  sphere->Delete();

  return 0;
}
