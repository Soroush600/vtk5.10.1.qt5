#include "vtkCallbackCommand.h"
#include "vtkCommand.h"
#include "vtkSphereSource.h"

#include <iostream>
#include <vector>

struct ProgressLog
{
  std::vector<double> Values;
};

static void OnProgress(vtkObject*, unsigned long eventId, void* clientData, void* callData)
{
  if (eventId != vtkCommand::ProgressEvent)
  {
    return;
  }
  ProgressLog* log = static_cast<ProgressLog*>(clientData);
  double* progress = static_cast<double*>(callData);
  if (log && progress)
  {
    log->Values.push_back(*progress);
  }
}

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
  ProgressLog log;

  vtkCallbackCommand* command = vtkCallbackCommand::New();
  command->SetCallback(OnProgress);
  command->SetClientData(&log);
  sphere.AddObserver(vtkCommand::ProgressEvent, command);
  command->Delete();

  sphere.Update();

  int failed = 0;
  failed |= Expect(log.Values.size() == 2, "Update should emit start and finish progress events");
  if (log.Values.size() == 2)
  {
    failed |= Expect(log.Values[0] == 0.0, "first progress value should be 0.0");
    failed |= Expect(log.Values[1] == 1.0, "last progress value should be 1.0");
  }
  failed |= Expect(sphere.GetProgress() == 1.0, "algorithm should remember the latest progress value");

  sphere.Update();
  failed |= Expect(log.Values.size() == 2, "cached Update should not emit progress events");

  return failed;
}
