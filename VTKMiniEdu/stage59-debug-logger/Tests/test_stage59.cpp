#include "vtkDebugLogger.h"

#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkDebugLogger logger;
  logger.Log("Render", "Renderer begin frame");
  logger.Log("Resource", "Upload points buffer");
  logger.Log("Render", "Renderer end frame");

  if (logger.GetNumberOfEntries() != 3)
  {
    return Fail("debug logger should store all entries");
  }
  if (logger.GetNumberOfEntries("Render") != 2 ||
      logger.GetNumberOfEntries("Resource") != 1)
  {
    return Fail("debug logger should count entries by category");
  }
  if (logger.GetEntry(1).Category != std::string("Resource") ||
      logger.GetEntry(1).Message != std::string("Upload points buffer"))
  {
    return Fail("debug logger should preserve entry category and message");
  }

  logger.Clear();
  if (logger.GetNumberOfEntries() != 0)
  {
    return Fail("debug logger should clear entries");
  }

  return 0;
}
