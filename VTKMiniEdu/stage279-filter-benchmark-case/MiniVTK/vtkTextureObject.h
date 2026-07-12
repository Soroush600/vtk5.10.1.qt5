#pragma once

#include "vtkObject.h"

#include <vector>

class vtkTextureObject : public vtkObject
{
public:
  enum TextureTarget
  {
    NoTarget = 0,
    Texture2D = 3553,
    DepthTexture2D = 36012
  };

  static vtkTextureObject* New()
  {
    return new vtkTextureObject();
  }

  bool Create2DFromRGBA(int width, int height, const unsigned char* pixels)
  {
    if (width <= 0 || height <= 0 || !pixels)
    {
      return false;
    }

    const int componentCount = 4;
    const int byteCount = width * height * componentCount;
    this->Pixels.assign(pixels, pixels + byteCount);
    this->Width = width;
    this->Height = height;
    this->Components = componentCount;
    this->Target = Texture2D;
    if (this->Handle == 0)
    {
      this->Handle = this->NextHandle();
    }
    this->UploadMTime = this->NextUploadTime();
    this->Modified();
    return true;
  }

  bool CreateDepthTexture(int width, int height, const unsigned char* depthValues)
  {
    if (width <= 0 || height <= 0 || !depthValues)
    {
      return false;
    }

    const int componentCount = 1;
    const int byteCount = width * height * componentCount;
    this->Pixels.assign(depthValues, depthValues + byteCount);
    this->Width = width;
    this->Height = height;
    this->Components = componentCount;
    this->Target = DepthTexture2D;
    if (this->Handle == 0)
    {
      this->Handle = this->NextHandle();
    }
    this->UploadMTime = this->NextUploadTime();
    this->Modified();
    return true;
  }

  void ReleaseGraphicsResources()
  {
    if (!this->IsCreated() && this->Pixels.empty() &&
      this->Width == 0 && this->Height == 0 && this->Components == 0)
    {
      return;
    }

    this->Handle = 0;
    this->Target = NoTarget;
    this->Width = 0;
    this->Height = 0;
    this->Components = 0;
    this->Pixels.clear();
    this->Modified();
  }

  bool IsCreated() const
  {
    return this->Handle != 0;
  }

  unsigned int GetHandle() const
  {
    return this->Handle;
  }

  TextureTarget GetTarget() const
  {
    return this->Target;
  }

  int GetWidth() const
  {
    return this->Width;
  }

  int GetHeight() const
  {
    return this->Height;
  }

  int GetComponents() const
  {
    return this->Components;
  }

  unsigned long GetUploadMTime() const
  {
    return this->UploadMTime;
  }

  const std::vector<unsigned char>& GetUploadedPixelsForDebug() const
  {
    return this->Pixels;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkTextureObject") ||
      this->vtkObject::IsA(typeName);
  }

protected:
  vtkTextureObject()
    : Handle(0),
      Target(NoTarget),
      Width(0),
      Height(0),
      Components(0),
      UploadMTime(0)
  {
  }

  virtual ~vtkTextureObject()
  {
  }

private:
  static unsigned int NextHandle()
  {
    static unsigned int next = 0;
    return ++next;
  }

  static unsigned long NextUploadTime()
  {
    static unsigned long next = 0;
    return ++next;
  }

  unsigned int Handle;
  TextureTarget Target;
  int Width;
  int Height;
  int Components;
  unsigned long UploadMTime;
  std::vector<unsigned char> Pixels;
};
