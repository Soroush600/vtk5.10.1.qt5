#include "vtkDebugLogger.h"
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
  vtkSphereSource sphere;
  vtkDebugLogger logger;

  int failed = 0;
  failed |= Expect(sphere.GetExecutive()->GetDebugLogger() == 0, "executive should start without debug logger");

  sphere.GetExecutive()->SetDebugLogger(&logger);
  failed |= Expect(sphere.GetExecutive()->GetDebugLogger() == &logger, "executive should store debug logger");

  sphere.Update();
  sphere.Update();

  failed |= Expect(logger.GetNumberOfEntries("pipeline") == 4, "pipeline trace should record both updates, execution and cache hit");
  failed |= Expect(logger.GetEntry(0).Category == "pipeline", "trace entry should use pipeline category");
  failed |= Expect(logger.GetEntry(0).Message == "REQUEST_DATA update", "first trace should record request update");
  failed |= Expect(logger.GetEntry(1).Message == "execute RequestData", "second trace should record execution");
  failed |= Expect(logger.GetEntry(2).Message == "REQUEST_DATA update", "cached update should still record request update");
  failed |= Expect(logger.GetEntry(3).Message == "cache hit", "cached update should record cache hit");

  sphere.GetExecutive()->SetDebugLogger(0);
  sphere.Modified();
  sphere.Update();
  failed |= Expect(logger.GetNumberOfEntries("pipeline") == 4, "disabled logger should not receive more trace entries");

  return failed;
}
