#pragma once

#include "vtkActor.h"
#include "vtkCamera.h"

#include <vector>

class vtkRenderer
{
public:
  void AddActor(vtkActor* actor) { this->Actors.push_back(actor); }
  int GetNumberOfActors() const { return static_cast<int>(this->Actors.size()); }
  vtkActor* GetActor(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Actors.size()))
    {
      return 0;
    }
    return this->Actors[static_cast<size_t>(index)];
  }

  vtkCamera* GetActiveCamera() { return &this->Camera; }

  void Render()
  {
    for (size_t i = 0; i < this->Actors.size(); ++i)
    {
      if (this->Actors[i])
      {
        this->Actors[i]->Render();
      }
    }
  }

private:
  std::vector<vtkActor*> Actors;
  vtkCamera Camera;
};
