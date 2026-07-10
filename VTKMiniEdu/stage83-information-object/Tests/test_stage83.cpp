#include "vtkExecutive.h"
#include "vtkInformation.h"
#include "vtkPipelineRequest.h"
#include "vtkSphereSource.h"

#include <iostream>
#include <string>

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
  vtkInformation information;
  information.SetInteger("piece", 2);
  information.SetString("source", "sphere");

  int failed = 0;
  failed |= Expect(information.IsA("vtkInformation"), "information should expose its type name");
  failed |= Expect(information.Has("piece"), "information should report integer keys");
  failed |= Expect(information.Has("source"), "information should report string keys");
  failed |= Expect(information.GetInteger("piece") == 2, "information should return integer values");
  failed |= Expect(std::string(information.GetString("source")) == "sphere", "information should return string values");
  failed |= Expect(information.GetInteger("missing", 9) == 9, "missing integer keys should return the supplied default");
  failed |= Expect(std::string(information.GetString("missing", "fallback")) == "fallback", "missing string keys should return the supplied default");

  vtkPipelineRequest request;
  request.GetInformation()->SetString("phase", "manual");
  failed |= Expect(std::string(request.GetInformation()->GetString("phase")) == "manual", "request should carry information");

  vtkSphereSource sphere;
  sphere.Update();

  const vtkPipelineRequest& lastRequest = sphere.GetExecutive()->GetLastRequest();
  failed |= Expect(lastRequest.GetInformation()->Has("request-name"), "executive request should carry request name information");
  failed |= Expect(std::string(lastRequest.GetInformation()->GetString("request-name")) == "REQUEST_DATA", "executive should name REQUEST_DATA requests");

  return failed;
}
