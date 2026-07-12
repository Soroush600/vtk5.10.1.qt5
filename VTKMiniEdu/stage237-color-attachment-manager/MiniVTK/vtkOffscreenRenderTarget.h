#pragma once

#include "vtkImageBuffer.h"
#include "vtkOpenGLFramebufferObject.h"
#include "vtkTextureObject.h"

#include <vector>

class vtkOffscreenRenderTarget
{
public:
  vtkOffscreenRenderTarget()
    : ColorTexture(0),
      DepthTexture(0),
      Width(0),
      Height(0),
      Rendering(false),
      FrameId(0)
  {
  }

  ~vtkOffscreenRenderTarget()
  {
    this->ReleaseGraphicsResources();
  }

  bool Allocate(int width, int height)
  {
    if (width <= 0 || height <= 0)
    {
      return false;
    }

    this->ReleaseGraphicsResources();
    this->Width = width;
    this->Height = height;

    std::vector<unsigned char> pixels(static_cast<size_t>(width * height * 4), 0);
    for (int i = 3; i < width * height * 4; i += 4)
    {
      pixels[static_cast<size_t>(i)] = 255;
    }

    this->ColorTexture = vtkTextureObject::New();
    if (!this->ColorTexture->Create2DFromRGBA(width, height, &pixels[0]))
    {
      this->ReleaseGraphicsResources();
      return false;
    }
    if (!this->Framebuffer.AttachColorTexture(this->ColorTexture))
    {
      this->ReleaseGraphicsResources();
      return false;
    }
    return true;
  }

  bool BeginRender()
  {
    if (!this->IsAllocated() || !this->Framebuffer.IsComplete())
    {
      return false;
    }
    this->Framebuffer.Bind();
    this->Rendering = this->Framebuffer.IsBound();
    if (this->Rendering)
    {
      ++this->FrameId;
    }
    return this->Rendering;
  }

  void EndRender()
  {
    this->Framebuffer.UnBind();
    this->Rendering = false;
  }

  bool ReadColorImage(vtkImageBuffer* image) const
  {
    if (!image || !this->IsAllocated() || !this->ColorTexture)
    {
      return false;
    }
    const std::vector<unsigned char>& pixels = this->ColorTexture->GetUploadedPixelsForDebug();
    if (pixels.empty())
    {
      return false;
    }
    image->SetPixels(this->Width, this->Height, 4, pixels);
    return true;
  }

  bool WriteColorImage(const vtkImageBuffer* image)
  {
    if (!image || !this->IsAllocated() || !this->ColorTexture ||
      image->GetWidth() != this->Width || image->GetHeight() != this->Height ||
      image->GetComponents() != 4)
    {
      return false;
    }
    return this->ColorTexture->Create2DFromRGBA(this->Width, this->Height,
      image->GetPixels().empty() ? 0 : &image->GetPixels()[0]);
  }

  bool AllocateDepthTexture()
  {
    if (!this->IsAllocated())
    {
      return false;
    }
    if (this->DepthTexture)
    {
      this->DepthTexture->UnRegister();
      this->DepthTexture = 0;
    }
    std::vector<unsigned char> depth(static_cast<size_t>(this->Width * this->Height), 255);
    this->DepthTexture = vtkTextureObject::New();
    if (!this->DepthTexture->CreateDepthTexture(this->Width, this->Height, &depth[0]))
    {
      this->DepthTexture->UnRegister();
      this->DepthTexture = 0;
      return false;
    }
    if (!this->Framebuffer.AttachDepthTexture(this->DepthTexture))
    {
      this->DepthTexture->UnRegister();
      this->DepthTexture = 0;
      return false;
    }
    return true;
  }

  bool ReadDepthImage(vtkImageBuffer* image) const
  {
    if (!image || !this->IsAllocated() || !this->DepthTexture)
    {
      return false;
    }
    const std::vector<unsigned char>& pixels = this->DepthTexture->GetUploadedPixelsForDebug();
    if (pixels.empty())
    {
      return false;
    }
    image->SetPixels(this->Width, this->Height, 1, pixels);
    return true;
  }

  void ReleaseGraphicsResources()
  {
    this->Framebuffer.ReleaseGraphicsResources();
    if (this->ColorTexture)
    {
      this->ColorTexture->UnRegister();
      this->ColorTexture = 0;
    }
    if (this->DepthTexture)
    {
      this->DepthTexture->UnRegister();
      this->DepthTexture = 0;
    }
    this->Width = 0;
    this->Height = 0;
    this->Rendering = false;
  }

  bool IsAllocated() const
  {
    return this->ColorTexture != 0 && this->Framebuffer.IsCreated();
  }

  bool IsRendering() const
  {
    return this->Rendering;
  }

  int GetWidth() const
  {
    return this->Width;
  }

  int GetHeight() const
  {
    return this->Height;
  }

  int GetFrameId() const
  {
    return this->FrameId;
  }

  vtkTextureObject* GetColorTexture() const
  {
    return this->ColorTexture;
  }

  bool HasDepthTexture() const
  {
    return this->DepthTexture != 0;
  }

  vtkTextureObject* GetDepthTexture() const
  {
    return this->DepthTexture;
  }

  vtkOpenGLFramebufferObject* GetFramebufferObject()
  {
    return &this->Framebuffer;
  }

private:
  vtkTextureObject* ColorTexture;
  vtkTextureObject* DepthTexture;
  vtkOpenGLFramebufferObject Framebuffer;
  int Width;
  int Height;
  bool Rendering;
  int FrameId;
};
