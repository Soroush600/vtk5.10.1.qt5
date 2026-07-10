#pragma once

#include "vtkAreaPicker.h"

class vtkInteractorStyleRubberBandPick
{
public:
  vtkInteractorStyleRubberBandPick()
    : StartX(0)
    , StartY(0)
    , CurrentX(0)
    , CurrentY(0)
    , Dragging(false)
  {
  }

  void OnLeftButtonDown(int x, int y)
  {
    this->StartX = x;
    this->StartY = y;
    this->CurrentX = x;
    this->CurrentY = y;
    this->Dragging = true;
    this->Picker.ClearSelection();
  }

  void OnMouseMove(int x, int y)
  {
    if (!this->Dragging)
    {
      return;
    }
    this->CurrentX = x;
    this->CurrentY = y;
  }

  void OnLeftButtonUp(int x, int y)
  {
    if (!this->Dragging)
    {
      return;
    }
    this->CurrentX = x;
    this->CurrentY = y;
    this->Dragging = false;

    const int xmin = this->StartX < this->CurrentX ? this->StartX : this->CurrentX;
    const int ymin = this->StartY < this->CurrentY ? this->StartY : this->CurrentY;
    const int xmax = this->StartX > this->CurrentX ? this->StartX : this->CurrentX;
    const int ymax = this->StartY > this->CurrentY ? this->StartY : this->CurrentY;
    this->Picker.SetArea(xmin, ymin, xmax - xmin, ymax - ymin);
  }

  bool GetIsDragging() const
  {
    return this->Dragging;
  }

  int GetCurrentX() const
  {
    return this->CurrentX;
  }

  int GetCurrentY() const
  {
    return this->CurrentY;
  }

  vtkAreaPicker* GetAreaPicker()
  {
    return &this->Picker;
  }

private:
  int StartX;
  int StartY;
  int CurrentX;
  int CurrentY;
  bool Dragging;
  vtkAreaPicker Picker;
};
