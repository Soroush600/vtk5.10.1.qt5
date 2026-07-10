#include "vtkImageBuffer.h"
#include "vtkMiniApplication.h"
#include "vtkOffscreenRenderTarget.h"
#include "vtkSelectionPass.h"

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

  vtkSelectionPass pass;
  vtkImageBuffer image;
  failed |= Expect(pass.EncodeIdToColor(1).x == 1, "id 1 should encode to red component 1");
  failed |= Expect(pass.EncodeIdToColor(256).y == 1, "id 256 should encode to green component 1");
  failed |= Expect(pass.DecodeColorToId(1, 0, 0) == 1, "rgb 1,0,0 should decode to id 1");
  failed |= Expect(pass.DecodeColorToId(0, 1, 0) == 256, "rgb 0,1,0 should decode to id 256");

  vtkOffscreenRenderTarget target;
  failed |= Expect(target.Allocate(3, 2), "offscreen target allocation should succeed");
  failed |= Expect(pass.RenderIdToTarget(513, &target), "selection pass should render id into target");
  failed |= Expect(target.ReadColorImage(&image), "selection color image should be readable");
  failed |= Expect(image.GetPixelComponent(0, 0, 0) == 1, "encoded id low byte should be red");
  failed |= Expect(image.GetPixelComponent(0, 0, 1) == 2, "encoded id high byte should be green");
  failed |= Expect(image.GetPixelComponent(0, 0, 2) == 0, "encoded id third byte should be blue");
  failed |= Expect(image.GetPixelComponent(0, 0, 3) == 255, "selection alpha should be opaque");
  failed |= Expect(pass.GetLastRenderedId() == 513, "selection pass should remember last rendered id");
  failed |= Expect(pass.ReadIdFromImage(&image, 0, 0) == 513, "selection pass should decode image pixel id");

  failed |= Expect(!pass.RenderIdToTarget(7, 0), "null target should be rejected");
  vtkOffscreenRenderTarget invalid;
  failed |= Expect(!pass.RenderIdToTarget(7, &invalid), "unallocated target should be rejected");
  failed |= Expect(pass.ReadIdFromImage(0, 0, 0) == 0, "null image should decode to id 0");

  const char* argv[] = {
    "stage110_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage110 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage110 should retain debug flag");

  return failed;
}
