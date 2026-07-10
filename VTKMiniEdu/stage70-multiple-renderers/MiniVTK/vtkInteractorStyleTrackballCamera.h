#pragma once

#include "vtkRenderer.h"

class vtkInteractorStyleTrackballCamera
{
public:
  vtkInteractorStyleTrackballCamera()
    : Renderer(0), LeftButtonDown(false), LastX(0), LastY(0)
  {
  }

  void SetRenderer(vtkRenderer* renderer) { this->Renderer = renderer; }

  void OnLeftButtonDown(int x, int y)
  {
    this->LeftButtonDown = true;
    this->LastX = x;
    this->LastY = y;
  }

  void OnLeftButtonUp(int x, int y)
  {
    (void)x;
    (void)y;
    this->LeftButtonDown = false;
  }

  void OnMouseMove(int x, int y)
  {
    if (!this->LeftButtonDown || !this->Renderer)
    {
      return;
    }
    const int dx = x - this->LastX;
    const int dy = y - this->LastY;
    this->Renderer->GetActiveCamera()->Azimuth(dx * 0.5);
    this->Renderer->GetActiveCamera()->Elevation(-dy * 0.5);
    this->LastX = x;
    this->LastY = y;
  }

  void OnMouseWheelForward()
  {
    if (this->Renderer)
    {
      this->Renderer->GetActiveCamera()->Dolly(1.1);
    }
  }

  void OnMouseWheelBackward()
  {
    if (this->Renderer)
    {
      this->Renderer->GetActiveCamera()->Dolly(1.0 / 1.1);
    }
  }

private:
  vtkRenderer* Renderer;
  bool LeftButtonDown;
  int LastX;
  int LastY;
};

