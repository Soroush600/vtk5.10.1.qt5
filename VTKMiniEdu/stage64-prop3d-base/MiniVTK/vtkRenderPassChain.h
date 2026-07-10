#pragma once

#include "vtkRenderPass.h"

#include <vector>

class vtkRenderPassChain
{
public:
  vtkRenderPassChain()
    : RenderCount(0)
  {
  }

  void AddPass(vtkRenderPass* pass)
  {
    this->Passes.push_back(pass);
  }

  int GetNumberOfPasses() const
  {
    return static_cast<int>(this->Passes.size());
  }

  vtkRenderPass* GetPass(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Passes.size()))
    {
      return 0;
    }
    return this->Passes[static_cast<size_t>(index)];
  }

  void Render(vtkRenderer* renderer)
  {
    ++this->RenderCount;
    for (size_t i = 0; i < this->Passes.size(); ++i)
    {
      if (this->Passes[i])
      {
        this->Passes[i]->Render(renderer);
      }
    }
  }

  int GetRenderCount() const { return this->RenderCount; }

private:
  std::vector<vtkRenderPass*> Passes;
  int RenderCount;
};
