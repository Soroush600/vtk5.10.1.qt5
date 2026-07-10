#include "vtkGPUResourceManager.h"
#include "vtkOpenGLBufferObject.h"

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
  vtkOpenGLBufferObject buffer;
  vtkGPUResourceManager manager;
  manager.RegisterBuffer("points", &buffer);

  const double values[6] = { 0.0, 0.0, 0.0, 1.0, 0.0, 0.0 };
  manager.UploadBufferIfNeeded("points", values, 2, 3, 10);
  manager.UploadBufferIfNeeded("points", values, 2, 3, 10);

  if (buffer.GetUploadCount() != 1)
  {
    return Fail("gpu resource manager should skip upload when source time is unchanged");
  }

  manager.UploadBufferIfNeeded("points", values, 2, 3, 11);
  if (buffer.GetUploadCount() != 1)
  {
    return Fail("same data should still avoid buffer upload even when source time changes");
  }
  if (manager.GetResourceBuildTime("points") != 11)
  {
    return Fail("resource manager should remember latest source time");
  }

  manager.ReleaseAll();
  if (buffer.GetNumberOfTuples() != 0 || manager.GetReleaseCount() != 1)
  {
    return Fail("resource manager should release registered resources");
  }

  return 0;
}
