#include "vtkImageBuffer.h"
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
  failed |= Expect(target.Allocate(4, 3), "offscreen allocation should succeed");
  failed |= Expect(!target.HasDepthTexture(), "color-only allocation should not create depth texture");
  failed |= Expect(target.AllocateDepthTexture(), "depth texture allocation should succeed");
  failed |= Expect(target.HasDepthTexture(), "target should report depth texture");
  failed |= Expect(target.GetDepthTexture() != 0, "target should expose depth texture");
  failed |= Expect(target.GetDepthTexture()->GetWidth() == 4, "depth texture width should match target");
  failed |= Expect(target.GetDepthTexture()->GetHeight() == 3, "depth texture height should match target");
  failed |= Expect(target.GetFramebufferObject()->HasDepthTexture(), "FBO should report depth texture attachment");
  failed |= Expect(target.GetFramebufferObject()->IsComplete(), "color and depth texture FBO should be complete");

  vtkImageBuffer depth;
  failed |= Expect(target.ReadDepthImage(&depth), "ReadDepthImage should copy depth texture data");
  failed |= Expect(depth.GetWidth() == 4, "depth image width should match target");
  failed |= Expect(depth.GetHeight() == 3, "depth image height should match target");
  failed |= Expect(depth.GetComponents() == 1, "depth image should have one component");
  failed |= Expect(depth.GetNumberOfBytes() == 4 * 3, "depth image byte count should match dimensions");
  failed |= Expect(depth.GetPixelComponent(0, 0, 0) == 255, "default depth should be far plane value");

  target.ReleaseGraphicsResources();
  failed |= Expect(!target.HasDepthTexture(), "release should clear depth texture");
  failed |= Expect(target.GetDepthTexture() == 0, "release should clear depth texture pointer");
  failed |= Expect(!target.ReadDepthImage(&depth), "released target should not read depth image");

  vtkOffscreenRenderTarget invalid;
  failed |= Expect(!invalid.AllocateDepthTexture(), "unallocated target cannot allocate depth texture");
  failed |= Expect(!invalid.ReadDepthImage(&depth), "unallocated target cannot read depth image");

  const char* argv[] = {
    "stage109_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage109 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage109 should retain debug flag");

  return failed;
}
