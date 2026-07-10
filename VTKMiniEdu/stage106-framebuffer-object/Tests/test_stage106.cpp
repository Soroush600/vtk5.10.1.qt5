#include "vtkMiniApplication.h"
#include "vtkOpenGLFramebufferObject.h"
#include "vtkTextureObject.h"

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

  vtkTextureObject* color = vtkTextureObject::New();
  const unsigned char pixels[] = {
    0, 0, 0, 255,
    255, 255, 255, 255,
    255, 0, 0, 255,
    0, 255, 0, 255
  };
  failed |= Expect(color->Create2DFromRGBA(2, 2, pixels), "color attachment texture should upload");

  vtkOpenGLFramebufferObject fbo;
  failed |= Expect(!fbo.IsCreated(), "new framebuffer should not own a handle");
  failed |= Expect(fbo.GetHandle() == 0u, "new framebuffer handle should be zero");
  failed |= Expect(!fbo.IsBound(), "new framebuffer should not be bound");
  failed |= Expect(!fbo.IsComplete(), "new framebuffer without attachments should be incomplete");

  failed |= Expect(fbo.AttachColorTexture(color), "valid color texture should attach");
  failed |= Expect(fbo.IsCreated(), "attaching texture should create framebuffer handle");
  failed |= Expect(fbo.GetHandle() != 0u, "created framebuffer should expose non-zero teaching handle");
  failed |= Expect(fbo.GetColorTexture() == color, "framebuffer should remember color attachment");
  failed |= Expect(fbo.GetWidth() == 2, "framebuffer width should follow color texture");
  failed |= Expect(fbo.GetHeight() == 2, "framebuffer height should follow color texture");
  failed |= Expect(fbo.IsComplete(), "framebuffer with color texture should be complete");

  fbo.AttachDepthBuffer(2, 2);
  failed |= Expect(fbo.HasDepthBuffer(), "depth attachment flag should be set");
  failed |= Expect(fbo.IsComplete(), "color and matching depth attachment should be complete");

  fbo.Bind();
  failed |= Expect(fbo.IsBound(), "Bind should mark framebuffer as bound");
  fbo.UnBind();
  failed |= Expect(!fbo.IsBound(), "UnBind should clear bound state");

  fbo.ReleaseGraphicsResources();
  failed |= Expect(!fbo.IsCreated(), "release should clear framebuffer handle");
  failed |= Expect(fbo.GetColorTexture() == 0, "release should detach color texture");
  failed |= Expect(!fbo.HasDepthBuffer(), "release should clear depth attachment");
  failed |= Expect(!fbo.IsComplete(), "released framebuffer should be incomplete");

  vtkOpenGLFramebufferObject invalid;
  failed |= Expect(!invalid.AttachColorTexture(0), "null color texture should be rejected");
  failed |= Expect(!invalid.IsCreated(), "invalid attachment should not create framebuffer");
  invalid.AttachDepthBuffer(4, 4);
  failed |= Expect(!invalid.IsComplete(), "depth-only teaching framebuffer should be incomplete");

  color->UnRegister();

  const char* argv[] = {
    "stage106_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage106 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage106 should retain debug flag");

  return failed;
}
