#include "vtkRenderState.h"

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

int main()
{
  vtkRenderState state;

  if (!state.GetUseDepthBuffer() || !state.GetUseDepthTest())
  {
    return Fail("render state should use depth buffer and depth test by default");
  }
  if (state.GetUseDepthPeeling())
  {
    return Fail("render state should not use depth peeling by default");
  }

  state.SetUseDepthBuffer(false);
  state.SetUseDepthTest(false);
  state.SetUseDepthPeeling(true);

  if (state.GetUseDepthBuffer())
  {
    return Fail("render state should allow disabling depth buffer writes");
  }
  if (state.GetUseDepthTest())
  {
    return Fail("render state should allow disabling depth test");
  }
  if (!state.GetUseDepthPeeling())
  {
    return Fail("render state should keep the selected depth strategy");
  }

  return 0;
}
