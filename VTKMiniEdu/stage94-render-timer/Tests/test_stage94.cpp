#include "vtkOpenGLPolyDataMapper.h"
#include "vtkRenderTimer.h"
#include "vtkRenderWindow.h"
#include "vtkRenderer.h"
#include "vtkSphereSource.h"
#include "vtkWin32OpenGLRenderWindow.h"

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
  int failed = 0;

  vtkRenderTimer timer;
  failed |= Expect(timer.GetFrameCount() == 0, "timer should start without frame samples");
  timer.StartFrame();
  timer.EndFrame();
  failed |= Expect(timer.GetFrameCount() == 1, "timer should count frame samples");
  failed |= Expect(timer.GetLastFrameMilliseconds() >= 0.0, "timer should record nonnegative frame time");

  vtkRenderWindow* window = vtkRenderWindow::New();
  vtkRenderer renderer;
  window->AddRenderer(&renderer);
  window->Render();
  failed |= Expect(window->GetRenderTimer()->GetFrameCount() == 1, "render window should time Render()");

  vtkSphereSource sphere;
  sphere.Update();
  failed |= Expect(sphere.GetRenderTimer()->GetPipelineUpdateCount() == 1, "algorithm should time pipeline update");
  failed |= Expect(sphere.GetRenderTimer()->GetLastPipelineUpdateMilliseconds() >= 0.0, "pipeline update time should be nonnegative");

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputConnection(sphere.GetOutputPort());
  mapper.BuildBufferObjects();
  failed |= Expect(mapper.GetRenderTimer()->GetMapperUploadCount() == 1, "mapper should time buffer upload");
  failed |= Expect(mapper.GetRenderTimer()->GetLastMapperUploadMilliseconds() >= 0.0, "mapper upload time should be nonnegative");

  window->Delete();
  return failed;
}
