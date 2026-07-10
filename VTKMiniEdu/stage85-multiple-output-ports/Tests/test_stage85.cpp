#include "vtkAlgorithmOutput.h"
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
  vtkSphereSource sphere;

  int failed = 0;
  failed |= Expect(sphere.GetNumberOfOutputPorts() == 1, "algorithm should start with one output port");
  failed |= Expect(sphere.GetOutputPort() == sphere.GetOutputPort(0), "legacy GetOutputPort should return port 0");
  failed |= Expect(sphere.GetOutputPort(0)->GetProducer() == &sphere, "output port 0 should know its producer");
  failed |= Expect(sphere.GetOutputPort(0)->GetIndex() == 0, "output port 0 should know its index");
  failed |= Expect(sphere.GetOutputPort(1) == 0, "missing output port should return null");

  vtkAlgorithmOutput* extraPort = sphere.AddOutputPort();
  failed |= Expect(extraPort != 0, "AddOutputPort should return a port object");
  failed |= Expect(sphere.GetNumberOfOutputPorts() == 2, "AddOutputPort should grow output port vector");
  failed |= Expect(sphere.GetOutputPort(1) == extraPort, "new output port should be retrievable");
  failed |= Expect(extraPort->GetProducer() == &sphere, "new output port should know its producer");
  failed |= Expect(extraPort->GetIndex() == 1, "new output port should know its index");

  return failed;
}
