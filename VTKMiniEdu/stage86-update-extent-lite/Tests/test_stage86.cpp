#include "vtkExecutive.h"
#include "vtkInformation.h"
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

static bool SameExtent(const int* actual, const int expected[6])
{
  for (int i = 0; i < 6; ++i)
  {
    if (actual[i] != expected[i])
    {
      return false;
    }
  }
  return true;
}

int main()
{
  vtkInformation information;
  int requested[6] = { 0, 3, 2, 5, 1, 4 };
  information.SetExtent("update-extent", requested);

  int fallback[6] = { -1, -1, -1, -1, -1, -1 };
  int output[6] = { 0, 0, 0, 0, 0, 0 };
  information.GetExtent("update-extent", output, fallback);

  int failed = 0;
  failed |= Expect(information.Has("update-extent"), "information should report extent keys");
  failed |= Expect(SameExtent(output, requested), "information should preserve six-component extents");

  vtkSphereSource sphere;
  int algorithmExtent[6] = { 10, 20, 0, 0, 4, 8 };
  sphere.SetUpdateExtent(algorithmExtent);
  sphere.Update();

  const vtkInformation* requestInfo = sphere.GetExecutive()->GetLastRequest().GetInformation();
  int observed[6] = { 0, 0, 0, 0, 0, 0 };
  requestInfo->GetExtent("update-extent", observed, fallback);

  failed |= Expect(SameExtent(observed, algorithmExtent), "executive request should carry algorithm update extent");

  sphere.ClearUpdateExtent();
  sphere.Update();

  int cleared[6] = { 0, 0, 0, 0, 0, 0 };
  sphere.GetExecutive()->GetLastRequest().GetInformation()->GetExtent("update-extent", cleared, fallback);
  failed |= Expect(SameExtent(cleared, fallback), "cleared update extent should not be written to the next request");

  return failed;
}
