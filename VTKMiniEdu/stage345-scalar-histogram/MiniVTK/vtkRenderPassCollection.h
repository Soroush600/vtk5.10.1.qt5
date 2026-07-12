#pragma once

#include "vtkRenderPass.h"

#include <vector>

class vtkRenderPassCollection
{
public:
  enum PassCategory
  {
    OpaquePass = 0,
    TranslucentPass = 1,
    OverlayPass = 2,
    NumberOfCategories = 3
  };

  void AddPass(PassCategory category, vtkRenderPass* pass)
  {
    if (!this->IsValidCategory(category) || !pass)
    {
      return;
    }
    this->Passes[static_cast<int>(category)].push_back(pass);
  }

  int GetNumberOfPasses() const
  {
    int count = 0;
    for (int i = 0; i < NumberOfCategories; ++i)
    {
      count += static_cast<int>(this->Passes[i].size());
    }
    return count;
  }

  int GetNumberOfPasses(PassCategory category) const
  {
    if (!this->IsValidCategory(category))
    {
      return 0;
    }
    return static_cast<int>(this->Passes[static_cast<int>(category)].size());
  }

  vtkRenderPass* GetPass(PassCategory category, int index) const
  {
    if (!this->IsValidCategory(category))
    {
      return 0;
    }
    const std::vector<vtkRenderPass*>& passes = this->Passes[static_cast<int>(category)];
    if (index < 0 || index >= static_cast<int>(passes.size()))
    {
      return 0;
    }
    return passes[static_cast<size_t>(index)];
  }

  void RenderCategory(PassCategory category, vtkRenderer* renderer)
  {
    if (!this->IsValidCategory(category))
    {
      return;
    }
    std::vector<vtkRenderPass*>& passes = this->Passes[static_cast<int>(category)];
    for (size_t i = 0; i < passes.size(); ++i)
    {
      if (passes[i])
      {
        passes[i]->Render(renderer);
      }
    }
  }

  void Clear()
  {
    for (int i = 0; i < NumberOfCategories; ++i)
    {
      this->Passes[i].clear();
    }
  }

private:
  bool IsValidCategory(PassCategory category) const
  {
    return category >= OpaquePass && category < NumberOfCategories;
  }

  std::vector<vtkRenderPass*> Passes[NumberOfCategories];
};
