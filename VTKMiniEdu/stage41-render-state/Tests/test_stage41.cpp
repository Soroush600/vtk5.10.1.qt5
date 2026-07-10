#include "vtkMiniViewer.h"
#include "vtkRenderState.h"

#include <cmath>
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

int main(int argc, char** argv)
{
  if (argc < 2)
  {
    return Fail("missing viewer test data path");
  }

  vtkMiniViewer viewer;

  if (!viewer.LoadPolyDataFile(argv[1]))
  {
    return Fail("viewer should still load a MiniVTK polydata file");
  }

  vtkRenderState state;
  state.SetRenderer(viewer.GetRenderer());
  state.SetCamera(viewer.GetRenderer()->GetActiveCamera());
  state.SetWindowSize(640, 320);
  state.SetFrameId(7);

  if (state.GetRenderer() != viewer.GetRenderer())
  {
    return Fail("render state should keep the renderer for the current frame");
  }
  if (state.GetCamera() != viewer.GetRenderer()->GetActiveCamera())
  {
    return Fail("render state should expose the camera used by the current frame");
  }
  if (state.GetWindowWidth() != 640 || state.GetWindowHeight() != 320)
  {
    return Fail("render state should keep the render window size");
  }
  if (std::fabs(state.GetAspectRatio() - 2.0) > 1e-9)
  {
    return Fail("render state should compute aspect ratio from window size");
  }
  if (state.GetFrameId() != 7)
  {
    return Fail("render state should keep a frame id for cache decisions");
  }

  return 0;
}
