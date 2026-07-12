#pragma once

#include "vtkActor.h"

class vtkInteractorStyleTrackballActor
{
public:
  vtkInteractorStyleTrackballActor()
    : Actor(0)
    , Dragging(false)
    , LastX(0)
    , LastY(0)
  {
  }

  void SetActor(vtkActor* actor)
  {
    this->Actor = actor;
    if (!this->Actor)
    {
      this->Dragging = false;
    }
  }

  vtkActor* GetActor() const
  {
    return this->Actor;
  }

  bool GetIsDragging() const
  {
    return this->Dragging;
  }

  int GetLastX() const
  {
    return this->LastX;
  }

  int GetLastY() const
  {
    return this->LastY;
  }

  void OnLeftButtonDown(int x, int y)
  {
    this->LastX = x;
    this->LastY = y;
    this->Dragging = this->Actor && this->Actor->GetDragable();
  }

  void OnMouseMove(int x, int y)
  {
    if (this->Dragging && this->Actor)
    {
      const double dx = static_cast<double>(x - this->LastX);
      const double dy = static_cast<double>(y - this->LastY);
      this->Actor->GetTransform()->Translate(dx, dy, 0.0);
    }
    this->LastX = x;
    this->LastY = y;
  }

  void OnLeftButtonUp(int x, int y)
  {
    this->OnMouseMove(x, y);
    this->Dragging = false;
  }

private:
  vtkActor* Actor;
  bool Dragging;
  int LastX;
  int LastY;
};
