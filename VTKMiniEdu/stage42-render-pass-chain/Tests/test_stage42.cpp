#include "vtkActor.h"
#include "vtkRenderPass.h"
#include "vtkRenderPassChain.h"
#include "vtkRenderer.h"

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
  vtkRenderer renderer;
  vtkActor actor;
  renderer.AddActor(&actor);

  vtkRenderPass first;
  vtkRenderPass second;
  vtkRenderPassChain chain;
  chain.AddPass(&first);
  chain.AddPass(&second);

  if (chain.GetNumberOfPasses() != 2)
  {
    return Fail("render pass chain should keep all added passes");
  }
  if (chain.GetPass(0) != &first || chain.GetPass(1) != &second)
  {
    return Fail("render pass chain should preserve pass order");
  }

  chain.Render(&renderer);

  if (first.GetRenderCount() != 1 || second.GetRenderCount() != 1)
  {
    return Fail("render pass chain should render every pass once");
  }
  if (first.GetLastActorCount() != 1 || second.GetLastActorCount() != 1)
  {
    return Fail("each render pass should receive the same renderer state");
  }

  return 0;
}
