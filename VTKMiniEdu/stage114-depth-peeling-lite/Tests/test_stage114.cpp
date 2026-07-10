#include "vtkHardwareSelector.h"
#include "vtkDepthPeelingPass.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLState.h"
#include "vtkRenderer.h"
#include "vtkTranslucentPass.h"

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

  vtkHardwareSelector selector;
  failed |= Expect(!selector.IsAllocated(), "new selector should not be allocated");
  failed |= Expect(selector.GetSelectedId() == 0, "new selector selected id should be zero");

  failed |= Expect(selector.SetArea(0, 0, 4, 3), "valid selector area should be accepted");
  failed |= Expect(selector.GetWidth() == 4, "selector width should be stored");
  failed |= Expect(selector.GetHeight() == 3, "selector height should be stored");
  failed |= Expect(selector.PrepareSelectionBuffer(), "selector should allocate offscreen selection target");
  failed |= Expect(selector.IsAllocated(), "selector should report allocated target");

  failed |= Expect(selector.RenderId(66051), "selector should render encoded id");
  failed |= Expect(selector.SelectPixel(0, 0), "selector should select a valid pixel");
  failed |= Expect(selector.GetSelectedId() == 66051, "selector should decode selected id");
  failed |= Expect(selector.GetSelectedX() == 0, "selector should remember selected x");
  failed |= Expect(selector.GetSelectedY() == 0, "selector should remember selected y");
  failed |= Expect(selector.GetSelectionImage()->GetWidth() == 4, "selector should expose selection image");
  failed |= Expect(selector.GetSelectionImage()->GetComponents() == 4, "selection image should be RGBA");

  failed |= Expect(!selector.SelectPixel(-1, 0), "negative x should be rejected");
  failed |= Expect(!selector.SelectPixel(4, 0), "x outside selection area should be rejected");
  failed |= Expect(selector.GetSelectedId() == 0, "failed selection should clear selected id");

  selector.ReleaseGraphicsResources();
  failed |= Expect(!selector.IsAllocated(), "release should clear selector target");
  failed |= Expect(selector.GetSelectionImage()->GetNumberOfBytes() == 0, "release should clear selection image");

  vtkHardwareSelector invalid;
  failed |= Expect(!invalid.SetArea(0, 0, 0, 3), "zero width selector area should be rejected");
  failed |= Expect(!invalid.PrepareSelectionBuffer(), "selector without area should not allocate");
  failed |= Expect(!invalid.RenderId(1), "unallocated selector should not render id");
  failed |= Expect(!invalid.SelectPixel(0, 0), "unallocated selector should not select pixel");

  const char* argv[] = {
    "stage114_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage114 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage114 should retain debug flag");

  vtkOpenGLState state;
  failed |= Expect(!state.GetBlendEnabled(), "new OpenGL state should start with blend disabled");
  failed |= Expect(state.GetBlendApplyCount() == 0, "new OpenGL state should not apply blend");
  state.SetBlendEnabled(false);
  failed |= Expect(state.GetBlendApplyCount() == 1, "first blend state write should be applied");
  state.SetBlendEnabled(false);
  failed |= Expect(state.GetBlendApplyCount() == 1, "same blend state should be cached");
  state.SetBlendEnabled(true);
  failed |= Expect(state.GetBlendEnabled(), "blend should be enabled");
  failed |= Expect(state.GetBlendApplyCount() == 2, "blend enable should be applied once");
  state.SetBlendEnabled(true);
  failed |= Expect(state.GetBlendApplyCount() == 2, "repeated blend enable should be skipped");
  state.SetBlendEnabled(false);
  failed |= Expect(!state.GetBlendEnabled(), "blend should be disabled again");
  failed |= Expect(state.GetBlendApplyCount() == 3, "blend disable should be applied once");

  vtkActor opaqueActor;
  vtkActor translucentActor;
  vtkActor hiddenActor;
  vtkActor edgeActor;
  translucentActor.GetProperty()->SetOpacity(0.35);
  hiddenActor.SetVisibility(false);
  hiddenActor.GetProperty()->SetOpacity(0.2);
  edgeActor.GetProperty()->SetOpacity(1.0);

  vtkRenderer renderer;
  renderer.AddActor(&opaqueActor);
  renderer.AddActor(&translucentActor);
  renderer.AddActor(&hiddenActor);
  renderer.AddActor(&edgeActor);

  vtkTranslucentPass pass;
  renderer.SetRenderPass(&pass);
  renderer.Render();

  failed |= Expect(pass.GetRenderCount() == 1, "translucent pass should be invoked once");
  failed |= Expect(pass.GetLastOpaqueCount() == 2, "opacity 1.0 actors should be opaque");
  failed |= Expect(pass.GetLastTranslucentCount() == 1, "opacity below 1.0 actor should be translucent");
  failed |= Expect(pass.GetLastSkippedCount() == 1, "hidden actors should be skipped");
  failed |= Expect(pass.GetBlendApplyCount() == 3, "translucent pass should disable, enable, then restore blend");
  failed |= Expect(!pass.GetLastBlendEnabled(), "translucent pass should restore blend to disabled");
  failed |= Expect(pass.GetOpaqueActor(0) == &opaqueActor, "opaque actor should keep insertion order");
  failed |= Expect(pass.GetOpaqueActor(1) == &edgeActor, "opacity 1.0 should stay opaque");
  failed |= Expect(pass.GetTranslucentActor(0) == &translucentActor, "translucent actor should be recorded");
  failed |= Expect(pass.GetTranslucentActor(1) == 0, "out of range translucent actor should return null");

  vtkDepthPeelingPass peeling;
  failed |= Expect(peeling.GetMaximumNumberOfPeels() == 4, "depth peeling should default to four peels");
  failed |= Expect(!peeling.IsAllocated(), "new depth peeling pass should not be allocated");
  failed |= Expect(!peeling.Allocate(0, 4), "invalid peel target width should be rejected");
  peeling.SetMaximumNumberOfPeels(3);
  failed |= Expect(peeling.GetMaximumNumberOfPeels() == 3, "maximum peels should be stored");
  failed |= Expect(peeling.Allocate(5, 4), "depth peeling pass should allocate peel targets");
  failed |= Expect(peeling.IsAllocated(), "depth peeling pass should report allocated targets");
  failed |= Expect(peeling.GetWidth() == 5, "depth peeling width should be stored");
  failed |= Expect(peeling.GetHeight() == 4, "depth peeling height should be stored");
  failed |= Expect(peeling.GetNumberOfAllocatedPeels() == 3, "depth peeling should allocate one target per peel");
  failed |= Expect(peeling.RenderPeels(&renderer), "depth peeling should render peel layers");
  failed |= Expect(peeling.GetLastPeelCount() == 3, "depth peeling should record rendered peel count");
  failed |= Expect(peeling.GetLastRendererActorCount() == renderer.GetNumberOfActors(), "depth peeling should remember renderer actor count");
  failed |= Expect(peeling.GetDepthImage(0) != 0, "first peel should expose depth image");
  failed |= Expect(peeling.GetDepthImage(0)->GetWidth() == 5, "depth image width should match target");
  failed |= Expect(peeling.GetDepthImage(0)->GetComponents() == 1, "depth image should be single component");
  failed |= Expect(peeling.GetDepthImage(2)->GetPixelComponent(0, 0, 0) < peeling.GetDepthImage(0)->GetPixelComponent(0, 0, 0), "later peels should store nearer teaching depth values");
  failed |= Expect(peeling.GetDepthImage(3) == 0, "out of range peel image should return null");
  peeling.ReleaseGraphicsResources();
  failed |= Expect(!peeling.IsAllocated(), "release should clear depth peeling targets");
  failed |= Expect(peeling.GetNumberOfAllocatedPeels() == 0, "release should clear peel target count");

  return failed;
}
