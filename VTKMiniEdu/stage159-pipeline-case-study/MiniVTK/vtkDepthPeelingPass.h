#pragma once

#include "vtkImageBuffer.h"
#include "vtkOffscreenRenderTarget.h"
#include "vtkRenderer.h"

#include <vector>

class vtkDepthPeelingPass
{
public:
  vtkDepthPeelingPass()
    : MaximumNumberOfPeels(4),
      Width(0),
      Height(0),
      LastPeelCount(0),
      LastRendererActorCount(0)
  {
  }

  void SetMaximumNumberOfPeels(int count)
  {
    this->MaximumNumberOfPeels = count > 0 ? count : 1;
  }

  int GetMaximumNumberOfPeels() const { return this->MaximumNumberOfPeels; }

  bool Allocate(int width, int height)
  {
    if (width <= 0 || height <= 0)
    {
      return false;
    }

    this->ReleaseGraphicsResources();
    this->Width = width;
    this->Height = height;
    this->Targets.resize(static_cast<size_t>(this->MaximumNumberOfPeels));
    this->DepthImages.resize(static_cast<size_t>(this->MaximumNumberOfPeels));
    for (int i = 0; i < this->MaximumNumberOfPeels; ++i)
    {
      if (!this->Targets[static_cast<size_t>(i)].Allocate(width, height) ||
        !this->Targets[static_cast<size_t>(i)].AllocateDepthTexture())
      {
        this->ReleaseGraphicsResources();
        return false;
      }
    }
    return true;
  }

  bool RenderPeels(vtkRenderer* renderer)
  {
    if (!this->IsAllocated() || !renderer)
    {
      return false;
    }

    this->LastPeelCount = 0;
    this->LastRendererActorCount = renderer->GetNumberOfActors();
    for (int i = 0; i < this->MaximumNumberOfPeels; ++i)
    {
      vtkOffscreenRenderTarget& target = this->Targets[static_cast<size_t>(i)];
      if (!target.BeginRender())
      {
        return false;
      }
      renderer->RenderActors();
      target.EndRender();
      this->WriteTeachingDepthLayer(i);
      if (!target.ReadDepthImage(&this->DepthImages[static_cast<size_t>(i)]))
      {
        return false;
      }
      ++this->LastPeelCount;
    }
    return true;
  }

  void ReleaseGraphicsResources()
  {
    for (size_t i = 0; i < this->Targets.size(); ++i)
    {
      this->Targets[i].ReleaseGraphicsResources();
    }
    this->Targets.clear();
    this->DepthImages.clear();
    this->Width = 0;
    this->Height = 0;
    this->LastPeelCount = 0;
    this->LastRendererActorCount = 0;
  }

  bool IsAllocated() const
  {
    return !this->Targets.empty() && this->Targets[0].IsAllocated();
  }

  int GetWidth() const { return this->Width; }
  int GetHeight() const { return this->Height; }
  int GetNumberOfAllocatedPeels() const { return static_cast<int>(this->Targets.size()); }
  int GetLastPeelCount() const { return this->LastPeelCount; }
  int GetLastRendererActorCount() const { return this->LastRendererActorCount; }

  vtkImageBuffer* GetDepthImage(int peelIndex)
  {
    if (peelIndex < 0 || peelIndex >= static_cast<int>(this->DepthImages.size()))
    {
      return 0;
    }
    return &this->DepthImages[static_cast<size_t>(peelIndex)];
  }

private:
  void WriteTeachingDepthLayer(int peelIndex)
  {
    vtkImageBuffer depth;
    depth.Allocate(this->Width, this->Height, 1);
    unsigned char value = static_cast<unsigned char>(255 - peelIndex * 32);
    for (int y = 0; y < this->Height; ++y)
    {
      for (int x = 0; x < this->Width; ++x)
      {
        depth.SetPixelComponent(x, y, 0, value);
      }
    }
    this->Targets[static_cast<size_t>(peelIndex)].GetDepthTexture()->CreateDepthTexture(
      this->Width,
      this->Height,
      depth.GetPixels().empty() ? 0 : &depth.GetPixels()[0]);
  }

  int MaximumNumberOfPeels;
  int Width;
  int Height;
  int LastPeelCount;
  int LastRendererActorCount;
  std::vector<vtkOffscreenRenderTarget> Targets;
  std::vector<vtkImageBuffer> DepthImages;
};
