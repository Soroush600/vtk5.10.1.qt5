#pragma once

#include "vtkActor.h"
#include "vtkOpenGLState.h"
#include "vtkRenderer.h"
#include "vtkRenderPass.h"

#include <vector>

class vtkTranslucentPass : public vtkRenderPass
{
public:
  vtkTranslucentPass()
    : RenderCount(0),
      LastSkippedCount(0)
  {
  }

  void Render(vtkRenderer* renderer) override
  {
    ++this->RenderCount;
    this->OpaqueActors.clear();
    this->TranslucentActors.clear();
    this->LastSkippedCount = 0;
    if (!renderer)
    {
      return;
    }

    for (int i = 0; i < renderer->GetNumberOfActors(); ++i)
    {
      vtkActor* actor = renderer->GetActor(i);
      if (!actor || !actor->GetVisibility())
      {
        ++this->LastSkippedCount;
        continue;
      }
      vtkProperty* property = actor->GetActiveProperty();
      if (property && property->IsTranslucent())
      {
        this->TranslucentActors.push_back(actor);
      }
      else
      {
        this->OpaqueActors.push_back(actor);
      }
    }

    this->State.Reset();
    this->State.SetBlendEnabled(false);
    for (size_t i = 0; i < this->OpaqueActors.size(); ++i)
    {
      this->OpaqueActors[i]->Render();
    }
    this->State.SetBlendEnabled(!this->TranslucentActors.empty());
    for (size_t i = 0; i < this->TranslucentActors.size(); ++i)
    {
      this->TranslucentActors[i]->Render();
    }
    this->State.SetBlendEnabled(false);
  }

  int GetRenderCount() const { return this->RenderCount; }
  int GetLastOpaqueCount() const { return static_cast<int>(this->OpaqueActors.size()); }
  int GetLastTranslucentCount() const { return static_cast<int>(this->TranslucentActors.size()); }
  int GetLastSkippedCount() const { return this->LastSkippedCount; }
  bool GetLastBlendEnabled() const { return this->State.GetBlendEnabled(); }
  int GetBlendApplyCount() const { return this->State.GetBlendApplyCount(); }

  vtkActor* GetOpaqueActor(int index) const
  {
    return this->GetActorAt(this->OpaqueActors, index);
  }

  vtkActor* GetTranslucentActor(int index) const
  {
    return this->GetActorAt(this->TranslucentActors, index);
  }

private:
  static vtkActor* GetActorAt(const std::vector<vtkActor*>& actors, int index)
  {
    if (index < 0 || index >= static_cast<int>(actors.size()))
    {
      return 0;
    }
    return actors[static_cast<size_t>(index)];
  }

  int RenderCount;
  int LastSkippedCount;
  vtkOpenGLState State;
  std::vector<vtkActor*> OpaqueActors;
  std::vector<vtkActor*> TranslucentActors;
};
