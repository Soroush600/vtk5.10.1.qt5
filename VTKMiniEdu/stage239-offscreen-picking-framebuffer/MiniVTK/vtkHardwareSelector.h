#pragma once

#include "vtkImageBuffer.h"
#include "vtkOffscreenRenderTarget.h"
#include "vtkSelectionPass.h"

class vtkHardwareSelector
{
public:
  vtkHardwareSelector()
    : X0(0),
      Y0(0),
      Width(0),
      Height(0),
      SelectedId(0),
      SelectedX(-1),
      SelectedY(-1)
  {
  }

  bool SetArea(int x0, int y0, int width, int height)
  {
    if (width <= 0 || height <= 0)
    {
      this->X0 = 0;
      this->Y0 = 0;
      this->Width = 0;
      this->Height = 0;
      return false;
    }
    this->X0 = x0;
    this->Y0 = y0;
    this->Width = width;
    this->Height = height;
    return true;
  }

  bool PrepareSelectionBuffer()
  {
    if (this->Width <= 0 || this->Height <= 0)
    {
      return false;
    }
    this->SelectionImage.Clear();
    return this->Target.Allocate(this->Width, this->Height);
  }

  bool RenderId(int id)
  {
    if (!this->Target.IsAllocated())
    {
      return false;
    }
    if (!this->Pass.RenderIdToTarget(id, &this->Target))
    {
      return false;
    }
    return this->Target.ReadColorImage(&this->SelectionImage);
  }

  bool SelectPixel(int x, int y)
  {
    if (x < 0 || y < 0 || x >= this->Width || y >= this->Height ||
      this->SelectionImage.GetNumberOfBytes() == 0)
    {
      this->ClearSelection();
      return false;
    }
    this->SelectedId = this->Pass.ReadIdFromImage(&this->SelectionImage, x, y);
    this->SelectedX = x + this->X0;
    this->SelectedY = y + this->Y0;
    return this->SelectedId != 0;
  }

  void ReleaseGraphicsResources()
  {
    this->Target.ReleaseGraphicsResources();
    this->SelectionImage.Clear();
    this->ClearSelection();
  }

  bool IsAllocated() const
  {
    return this->Target.IsAllocated();
  }

  int GetWidth() const { return this->Width; }
  int GetHeight() const { return this->Height; }
  int GetSelectedId() const { return this->SelectedId; }
  int GetSelectedX() const { return this->SelectedX; }
  int GetSelectedY() const { return this->SelectedY; }
  vtkImageBuffer* GetSelectionImage() { return &this->SelectionImage; }

private:
  void ClearSelection()
  {
    this->SelectedId = 0;
    this->SelectedX = -1;
    this->SelectedY = -1;
  }

  int X0;
  int Y0;
  int Width;
  int Height;
  int SelectedId;
  int SelectedX;
  int SelectedY;
  vtkOffscreenRenderTarget Target;
  vtkSelectionPass Pass;
  vtkImageBuffer SelectionImage;
};
