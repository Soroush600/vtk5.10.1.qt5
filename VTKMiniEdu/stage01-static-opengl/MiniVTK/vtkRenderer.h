#pragma once

#include "vtkActor.h"

#include <vector>

class vtkRenderer
{
public:
  void AddActor(vtkActor* actor)
  {
    this->Actors.push_back(actor);
  }

  int GetNumberOfActors() const
  {
    return static_cast<int>(this->Actors.size());
  }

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
};

