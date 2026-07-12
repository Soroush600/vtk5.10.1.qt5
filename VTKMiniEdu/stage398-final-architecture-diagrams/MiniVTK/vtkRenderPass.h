#pragma once

class vtkRenderer;

class vtkRenderPass
{
public:
  vtkRenderPass()
    : RenderCount(0),
      LastActorCount(0)
  {
  }

  virtual void Render(vtkRenderer* renderer);

  int GetRenderCount() const { return this->RenderCount; }
  int GetLastActorCount() const { return this->LastActorCount; }

private:
  int RenderCount;
  int LastActorCount;
};
