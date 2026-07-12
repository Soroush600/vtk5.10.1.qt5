#pragma once

#include "vtkHardwareSelector.h"

class vtkHardwarePickResult
{
public:
  vtkHardwarePickResult()
    : Id(0)
    , ScreenX(-1)
    , ScreenY(-1)
  {
  }

  bool Capture(const vtkHardwareSelector* selector)
  {
    this->Clear();
    if (!selector || selector->GetSelectedId() == 0)
    {
      return false;
    }

    this->Id = selector->GetSelectedId();
    this->ScreenX = selector->GetSelectedX();
    this->ScreenY = selector->GetSelectedY();
    return true;
  }

  bool IsValid() const
  {
    return this->Id != 0;
  }

  int GetId() const
  {
    return this->Id;
  }

  int GetScreenX() const
  {
    return this->ScreenX;
  }

  int GetScreenY() const
  {
    return this->ScreenY;
  }

  void Clear()
  {
    this->Id = 0;
    this->ScreenX = -1;
    this->ScreenY = -1;
  }

private:
  int Id;
  int ScreenX;
  int ScreenY;
};
