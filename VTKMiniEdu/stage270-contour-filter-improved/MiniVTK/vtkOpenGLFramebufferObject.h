#pragma once

#include "vtkTextureObject.h"

class vtkOpenGLFramebufferObject
{
public:
  vtkOpenGLFramebufferObject()
    : Handle(0),
      Bound(false),
      ColorTexture(0),
      DepthTexture(0),
      Width(0),
      Height(0),
      DepthWidth(0),
      DepthHeight(0),
      DepthBuffer(false)
  {
  }

  bool AttachColorTexture(vtkTextureObject* texture)
  {
    if (!texture || !texture->IsCreated() ||
      texture->GetWidth() <= 0 || texture->GetHeight() <= 0)
    {
      return false;
    }
    if (this->Handle == 0)
    {
      this->Handle = this->NextHandle();
    }
    this->ColorTexture = texture;
    this->Width = texture->GetWidth();
    this->Height = texture->GetHeight();
    return true;
  }

  void AttachDepthBuffer(int width, int height)
  {
    if (width <= 0 || height <= 0)
    {
      this->DepthBuffer = false;
      this->DepthWidth = 0;
      this->DepthHeight = 0;
      return;
    }
    if (this->Handle == 0)
    {
      this->Handle = this->NextHandle();
    }
    this->DepthBuffer = true;
    this->DepthWidth = width;
    this->DepthHeight = height;
  }

  bool AttachDepthTexture(vtkTextureObject* texture)
  {
    if (!texture || !texture->IsCreated() ||
      texture->GetTarget() != vtkTextureObject::DepthTexture2D ||
      texture->GetWidth() <= 0 || texture->GetHeight() <= 0)
    {
      return false;
    }
    if (this->Handle == 0)
    {
      this->Handle = this->NextHandle();
    }
    this->DepthTexture = texture;
    this->DepthBuffer = true;
    this->DepthWidth = texture->GetWidth();
    this->DepthHeight = texture->GetHeight();
    return true;
  }

  void Bind()
  {
    if (this->IsCreated())
    {
      this->Bound = true;
    }
  }

  void UnBind()
  {
    this->Bound = false;
  }

  void ReleaseGraphicsResources()
  {
    this->Handle = 0;
    this->Bound = false;
    this->ColorTexture = 0;
    this->DepthTexture = 0;
    this->Width = 0;
    this->Height = 0;
    this->DepthWidth = 0;
    this->DepthHeight = 0;
    this->DepthBuffer = false;
  }

  bool IsCreated() const
  {
    return this->Handle != 0;
  }

  unsigned int GetHandle() const
  {
    return this->Handle;
  }

  bool IsBound() const
  {
    return this->Bound;
  }

  vtkTextureObject* GetColorTexture() const
  {
    return this->ColorTexture;
  }

  int GetWidth() const
  {
    return this->Width;
  }

  int GetHeight() const
  {
    return this->Height;
  }

  bool HasDepthBuffer() const
  {
    return this->DepthBuffer;
  }

  bool HasDepthTexture() const
  {
    return this->DepthTexture != 0;
  }

  vtkTextureObject* GetDepthTexture() const
  {
    return this->DepthTexture;
  }

  bool IsComplete() const
  {
    if (!this->ColorTexture || !this->ColorTexture->IsCreated())
    {
      return false;
    }
    if (!this->DepthBuffer)
    {
      return true;
    }
    return this->DepthWidth == this->Width && this->DepthHeight == this->Height;
  }

private:
  static unsigned int NextHandle()
  {
    static unsigned int next = 1000;
    return ++next;
  }

  unsigned int Handle;
  bool Bound;
  vtkTextureObject* ColorTexture;
  vtkTextureObject* DepthTexture;
  int Width;
  int Height;
  int DepthWidth;
  int DepthHeight;
  bool DepthBuffer;
};
