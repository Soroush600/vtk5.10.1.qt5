#include "vtkHardwareSelector.h"
#include "vtkMiniApplication.h"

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
    "stage111_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage111 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage111 should retain debug flag");

  return failed;
}
