#include "vtkExecutive.h"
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
  vtkExecutive* executive = sphere.GetExecutive();

  int failed = 0;
  failed |= Expect(executive != 0, "algorithm should own an executive");
  failed |= Expect(executive->GetAlgorithm() == &sphere, "executive should know its algorithm");
  failed |= Expect(executive->GetUpdateCount() == 0, "executive should start with zero update count");

  sphere.Update();

  failed |= Expect(sphere.GetExecuteCount() == 1, "first Update should execute the algorithm");
  failed |= Expect(executive->GetUpdateCount() == 1, "algorithm Update should pass through executive");
  failed |= Expect(sphere.GetOutput()->GetNumberOfPoints() > 0, "executive-driven update should produce output");

  sphere.Update();

  failed |= Expect(sphere.GetExecuteCount() == 1, "cached Update should not execute RequestData again");
  failed |= Expect(executive->GetUpdateCount() == 2, "executive should still see every Update call");

  return failed;
}
