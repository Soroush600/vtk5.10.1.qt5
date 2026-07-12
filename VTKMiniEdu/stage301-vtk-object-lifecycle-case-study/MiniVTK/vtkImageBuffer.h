#pragma once

#include <cstddef>
#include <vector>

class vtkImageBuffer
{
public:
  vtkImageBuffer()
    : Width(0),
      Height(0),
      Components(0)
  {
  }

  void Allocate(int width, int height, int components)
  {
    if (width <= 0 || height <= 0 || components <= 0)
    {
      this->Clear();
      return;
    }
    this->Width = width;
    this->Height = height;
    this->Components = components;
    this->Pixels.assign(static_cast<size_t>(width * height * components), 0);
  }

  void SetPixels(int width, int height, int components, const std::vector<unsigned char>& pixels)
  {
    if (width <= 0 || height <= 0 || components <= 0 ||
      pixels.size() != static_cast<size_t>(width * height * components))
    {
      this->Clear();
      return;
    }
    this->Width = width;
    this->Height = height;
    this->Components = components;
    this->Pixels = pixels;
  }

  void Clear()
  {
    this->Width = 0;
    this->Height = 0;
    this->Components = 0;
    this->Pixels.clear();
  }

  int GetWidth() const { return this->Width; }
  int GetHeight() const { return this->Height; }
  int GetComponents() const { return this->Components; }
  int GetNumberOfBytes() const { return static_cast<int>(this->Pixels.size()); }

  unsigned char GetPixelComponent(int x, int y, int component) const
  {
    const size_t index = this->GetFlatIndex(x, y, component);
    if (index >= this->Pixels.size())
    {
      return 0;
    }
    return this->Pixels[index];
  }

  void SetPixelComponent(int x, int y, int component, unsigned char value)
  {
    const size_t index = this->GetFlatIndex(x, y, component);
    if (index >= this->Pixels.size())
    {
      return;
    }
    this->Pixels[index] = value;
  }

  const std::vector<unsigned char>& GetPixels() const
  {
    return this->Pixels;
  }

private:
  size_t GetFlatIndex(int x, int y, int component) const
  {
    if (x < 0 || y < 0 || component < 0 ||
      x >= this->Width || y >= this->Height || component >= this->Components)
    {
      return static_cast<size_t>(-1);
    }
    return static_cast<size_t>((y * this->Width + x) * this->Components + component);
  }

  int Width;
  int Height;
  int Components;
  std::vector<unsigned char> Pixels;
};
