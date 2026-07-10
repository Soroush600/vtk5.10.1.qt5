#include "vtkMiniApplication.h"
#include "vtkOffscreenRenderTarget.h"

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

  vtkOffscreenRenderTarget target;
  failed |= Expect(!target.IsAllocated(), "new offscreen target should not be allocated");
  failed |= Expect(!target.IsRendering(), "new offscreen target should not be rendering");
  failed |= Expect(target.GetWidth() == 0, "new offscreen target width should be zero");
  failed |= Expect(target.GetHeight() == 0, "new offscreen target height should be zero");

  failed |= Expect(target.Allocate(4, 3), "valid offscreen target allocation should succeed");
  failed |= Expect(target.IsAllocated(), "allocated target should report allocated");
  failed |= Expect(target.GetWidth() == 4, "allocated target should remember width");
  failed |= Expect(target.GetHeight() == 3, "allocated target should remember height");
  failed |= Expect(target.GetColorTexture() != 0, "allocated target should create color texture");
  failed |= Expect(target.GetFramebufferObject()->IsComplete(), "allocated target should create complete FBO");

  failed |= Expect(target.BeginRender(), "BeginRender should bind a complete FBO");
  failed |= Expect(target.IsRendering(), "target should report rendering after BeginRender");
  failed |= Expect(target.GetFramebufferObject()->IsBound(), "BeginRender should bind FBO");
  failed |= Expect(target.GetFrameId() == 1, "first BeginRender should advance frame id");

  target.EndRender();
  failed |= Expect(!target.IsRendering(), "EndRender should clear rendering flag");
  failed |= Expect(!target.GetFramebufferObject()->IsBound(), "EndRender should unbind FBO");

  failed |= Expect(target.BeginRender(), "second BeginRender should succeed");
  failed |= Expect(target.GetFrameId() == 2, "second BeginRender should advance frame id");
  target.EndRender();

  target.ReleaseGraphicsResources();
  failed |= Expect(!target.IsAllocated(), "release should clear allocation");
  failed |= Expect(target.GetColorTexture() == 0, "release should clear color texture pointer");
  failed |= Expect(!target.GetFramebufferObject()->IsComplete(), "release should make FBO incomplete");

  vtkOffscreenRenderTarget invalid;
  failed |= Expect(!invalid.Allocate(0, 3), "zero width allocation should fail");
  failed |= Expect(!invalid.Allocate(4, 0), "zero height allocation should fail");
  failed |= Expect(!invalid.BeginRender(), "BeginRender without allocation should fail");

  const char* argv[] = {
    "stage107_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage107 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage107 should retain debug flag");

  return failed;
}
