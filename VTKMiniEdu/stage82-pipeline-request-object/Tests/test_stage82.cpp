#include "vtkExecutive.h"
#include "vtkPipelineRequest.h"
#include "vtkSphereSource.h"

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
  vtkPipelineRequest request;
  int failed = 0;
  failed |= Expect(request.GetRequestType() == VTK_REQUEST_DATA, "default request should be REQUEST_DATA");
  failed |= Expect(request.IsA("vtkPipelineRequest"), "request should expose its type name");

  request.SetRequestType(VTK_REQUEST_INFORMATION);
  failed |= Expect(request.GetRequestType() == VTK_REQUEST_INFORMATION, "request type should be mutable");

  vtkSphereSource sphere;
  vtkExecutive* executive = sphere.GetExecutive();
  failed |= Expect(executive->GetLastRequestType() == VTK_REQUEST_NONE, "executive should start with no request");

  sphere.Update();

  failed |= Expect(executive->GetUpdateCount() == 1, "executive should still count Update calls");
  failed |= Expect(executive->GetLastRequestType() == VTK_REQUEST_DATA, "Update should dispatch a REQUEST_DATA request");
  failed |= Expect(executive->GetLastRequest().GetRequestType() == VTK_REQUEST_DATA, "executive should retain the last request object");
  failed |= Expect(sphere.GetExecuteCount() == 1, "REQUEST_DATA should execute algorithm data generation");

  return failed;
}
