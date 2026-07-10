#pragma once

#include "vtkActor.h"

#include <vector>

class vtkAreaPicker
{
public:
  vtkAreaPicker()
    : X0(0)
    , Y0(0)
    , X1(-1)
    , Y1(-1)
    , ActiveArea(false)
  {
  }

  bool SetArea(int x, int y, int width, int height)
  {
    this->ClearSelection();
    if (width <= 0 || height <= 0)
    {
      this->ActiveArea = false;
      this->X0 = 0;
      this->Y0 = 0;
      this->X1 = -1;
      this->Y1 = -1;
      return false;
    }

    this->X0 = x;
    this->Y0 = y;
    this->X1 = x + width;
    this->Y1 = y + height;
    this->ActiveArea = true;
    return true;
  }

  bool HasArea() const
  {
    return this->ActiveArea;
  }

  bool ContainsScreenPoint(int x, int y) const
  {
    return this->ActiveArea &&
      x >= this->X0 && x <= this->X1 &&
      y >= this->Y0 && y <= this->Y1;
  }

  bool AddActorIfInside(vtkActor* actor, int screenX, int screenY)
  {
    if (!actor || !this->ContainsScreenPoint(screenX, screenY))
    {
      return false;
    }
    this->PickedActors.push_back(actor);
    return true;
  }

  int GetNumberOfPickedActors() const
  {
    return static_cast<int>(this->PickedActors.size());
  }

  vtkActor* GetPickedActor(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->PickedActors.size()))
    {
      return 0;
    }
    return this->PickedActors[static_cast<size_t>(index)];
  }

  void ClearSelection()
  {
    this->PickedActors.clear();
  }

private:
  int X0;
  int Y0;
  int X1;
  int Y1;
  bool ActiveArea;
  std::vector<vtkActor*> PickedActors;
};
