#include "vtkRenderWindow.h"
#include "vtkRenderer.h"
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
  vtkRenderWindow* window = vtkRenderWindow::New();
  vtkRenderer renderer;
  renderer.SetViewport(0.25, 0.25, 0.75, 0.75);

  int failed = 0;
  window->AddRenderer(&renderer);
  window->SetSizeForTesting(800, 600);
  window->SetPixelRatioForTesting(2.0, 2.0);

  failed |= Expect(window->GetWindowWidth() == 800, "logical window width should be stored");
  failed |= Expect(window->GetWindowHeight() == 600, "logical window height should be stored");
  failed |= Expect(window->GetFramebufferWidth() == 1600, "framebuffer width should include pixel ratio");
  failed |= Expect(window->GetFramebufferHeight() == 1200, "framebuffer height should include pixel ratio");

  window->Render();
  failed |= Expect(renderer.GetLastViewportX() == 400, "viewport x should use framebuffer pixels");
  failed |= Expect(renderer.GetLastViewportY() == 300, "viewport y should use framebuffer pixels");
  failed |= Expect(renderer.GetLastViewportWidth() == 800, "viewport width should use framebuffer pixels");
  failed |= Expect(renderer.GetLastViewportHeight() == 600, "viewport height should use framebuffer pixels");

  window->SetPixelRatioForTesting(0.0, -1.0);
  failed |= Expect(window->GetFramebufferWidth() == 800, "invalid pixel ratio should fall back to 1x width");
  failed |= Expect(window->GetFramebufferHeight() == 600, "invalid pixel ratio should fall back to 1x height");

  window->Delete();
  return failed;
}
