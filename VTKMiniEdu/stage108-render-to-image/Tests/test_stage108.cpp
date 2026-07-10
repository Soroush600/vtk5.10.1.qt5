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

  vtkImageBuffer image;
  failed |= Expect(image.GetWidth() == 0, "new image width should be zero");
  failed |= Expect(image.GetHeight() == 0, "new image height should be zero");
  failed |= Expect(image.GetComponents() == 0, "new image component count should be zero");
  failed |= Expect(image.GetNumberOfBytes() == 0, "new image byte count should be zero");

  vtkOffscreenRenderTarget target;
  failed |= Expect(target.Allocate(3, 2), "offscreen allocation should succeed");
  failed |= Expect(target.BeginRender(), "BeginRender should succeed before readback");
  target.EndRender();
  failed |= Expect(target.ReadColorImage(&image), "ReadColorImage should copy offscreen color buffer");
  failed |= Expect(image.GetWidth() == 3, "read image width should match target");
  failed |= Expect(image.GetHeight() == 2, "read image height should match target");
  failed |= Expect(image.GetComponents() == 4, "read image should be RGBA");
  failed |= Expect(image.GetNumberOfBytes() == 3 * 2 * 4, "read image byte count should match dimensions");
  failed |= Expect(image.GetPixelComponent(0, 0, 3) == 255, "default offscreen alpha should be opaque");

  image.SetPixelComponent(1, 1, 0, 128);
  failed |= Expect(image.GetPixelComponent(1, 1, 0) == 128, "image should allow pixel component edits");
  image.Clear();
  failed |= Expect(image.GetNumberOfBytes() == 0, "clear should remove image bytes");

  vtkOffscreenRenderTarget invalid;
  failed |= Expect(!invalid.ReadColorImage(&image), "unallocated target should not read image");
  failed |= Expect(!target.ReadColorImage(0), "null image pointer should be rejected");

  const char* argv[] = {
    "stage108_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage108 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage108 should retain debug flag");

  return failed;
}
