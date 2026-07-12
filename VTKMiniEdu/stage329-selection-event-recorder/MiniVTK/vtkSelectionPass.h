#pragma once

#include "vtkImageBuffer.h"
#include "vtkOffscreenRenderTarget.h"

struct vtkRGBColor
{
  int x;
  int y;
  int z;
};

class vtkSelectionPass
{
public:
  vtkSelectionPass()
    : LastRenderedId(0)
  {
  }

  vtkRGBColor EncodeIdToColor(int id) const
  {
    if (id < 0)
    {
      id = 0;
    }
    vtkRGBColor color = {
      id & 0xff,
      (id >> 8) & 0xff,
      (id >> 16) & 0xff
    };
    return color;
  }

  int DecodeColorToId(int r, int g, int b) const
  {
    return (r & 0xff) | ((g & 0xff) << 8) | ((b & 0xff) << 16);
  }

  bool RenderIdToTarget(int id, vtkOffscreenRenderTarget* target)
  {
    if (!target || !target->IsAllocated())
    {
      return false;
    }
    vtkImageBuffer image;
    image.Allocate(target->GetWidth(), target->GetHeight(), 4);
    const vtkRGBColor color = this->EncodeIdToColor(id);
    for (int y = 0; y < image.GetHeight(); ++y)
    {
      for (int x = 0; x < image.GetWidth(); ++x)
      {
        image.SetPixelComponent(x, y, 0, static_cast<unsigned char>(color.x));
        image.SetPixelComponent(x, y, 1, static_cast<unsigned char>(color.y));
        image.SetPixelComponent(x, y, 2, static_cast<unsigned char>(color.z));
        image.SetPixelComponent(x, y, 3, 255);
      }
    }
    if (!target->WriteColorImage(&image))
    {
      return false;
    }
    this->LastRenderedId = id;
    return true;
  }

  int ReadIdFromImage(const vtkImageBuffer* image, int x, int y) const
  {
    if (!image || image->GetComponents() < 3)
    {
      return 0;
    }
    return this->DecodeColorToId(
      image->GetPixelComponent(x, y, 0),
      image->GetPixelComponent(x, y, 1),
      image->GetPixelComponent(x, y, 2));
  }

  int GetLastRenderedId() const
  {
    return this->LastRenderedId;
  }

private:
  int LastRenderedId;
};
