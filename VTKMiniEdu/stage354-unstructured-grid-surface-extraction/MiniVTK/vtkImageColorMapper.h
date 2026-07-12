#pragma once

#include "vtkImageData.h"

#include <vector>

class vtkImageColorMapper
{
public:
  vtkImageColorMapper()
    : Input(0),
      SliceIndex(0),
      Width(0),
      Height(0),
      ScalarMinimum(0.0),
      ScalarMaximum(0.0),
      UseWindowLevel(false),
      ColorWindow(1.0),
      ColorLevel(0.5)
  {
  }

  void SetInputData(vtkImageData* input)
  {
    this->Input = input;
    this->ClearPixels();
  }

  vtkImageData* GetInput() const
  {
    return this->Input;
  }

  void SetSliceIndex(int index)
  {
    this->SliceIndex = index;
  }

  int GetSliceIndex() const
  {
    return this->SliceIndex;
  }

  void SetColorWindowLevel(double window, double level)
  {
    this->ColorWindow = window > 0.0 ? window : 1.0;
    this->ColorLevel = level;
    this->UseWindowLevel = true;
  }

  bool UpdateColors()
  {
    this->ClearPixels();
    if (!this->Input || !this->HasValidInput() ||
      this->SliceIndex < 0 || this->SliceIndex >= this->Input->GetDimension(2))
    {
      return false;
    }

    this->Width = this->Input->GetDimension(0);
    this->Height = this->Input->GetDimension(1);
    this->Pixels.assign(static_cast<size_t>(this->Width * this->Height * 4), 0);

    this->ScanScalarRange();
    const double rangeMin = this->UseWindowLevel ?
      this->ColorLevel - this->ColorWindow * 0.5 : this->ScalarMinimum;
    const double rangeMax = this->UseWindowLevel ?
      this->ColorLevel + this->ColorWindow * 0.5 : this->ScalarMaximum;

    for (int j = 0; j < this->Height; ++j)
    {
      for (int i = 0; i < this->Width; ++i)
      {
        const double scalar = this->Input->GetScalarValue(i, j, this->SliceIndex);
        const unsigned char gray = this->MapScalarToGray(scalar, rangeMin, rangeMax);
        const int offset = this->ComputePixelOffset(i, j);
        this->Pixels[static_cast<size_t>(offset + 0)] = gray;
        this->Pixels[static_cast<size_t>(offset + 1)] = gray;
        this->Pixels[static_cast<size_t>(offset + 2)] = gray;
        this->Pixels[static_cast<size_t>(offset + 3)] = 255;
      }
    }
    return true;
  }

  int GetWidth() const
  {
    return this->Width;
  }

  int GetHeight() const
  {
    return this->Height;
  }

  int GetNumberOfPixels() const
  {
    return this->Width * this->Height;
  }

  double GetScalarMinimum() const
  {
    return this->ScalarMinimum;
  }

  double GetScalarMaximum() const
  {
    return this->ScalarMaximum;
  }

  unsigned char GetPixelComponent(int x, int y, int component) const
  {
    if (x < 0 || y < 0 || component < 0 || component >= 4 ||
      x >= this->Width || y >= this->Height)
    {
      return 0;
    }
    return this->Pixels[static_cast<size_t>(this->ComputePixelOffset(x, y) + component)];
  }

private:
  bool HasValidInput() const
  {
    return this->Input->GetDimension(0) > 0 &&
      this->Input->GetDimension(1) > 0 &&
      this->Input->GetDimension(2) > 0;
  }

  void ClearPixels()
  {
    this->Width = 0;
    this->Height = 0;
    this->ScalarMinimum = 0.0;
    this->ScalarMaximum = 0.0;
    this->Pixels.clear();
  }

  void ScanScalarRange()
  {
    bool hasValue = false;
    for (int j = 0; j < this->Height; ++j)
    {
      for (int i = 0; i < this->Width; ++i)
      {
        const double value = this->Input->GetScalarValue(i, j, this->SliceIndex);
        if (!hasValue)
        {
          this->ScalarMinimum = value;
          this->ScalarMaximum = value;
          hasValue = true;
        }
        else
        {
          if (value < this->ScalarMinimum) this->ScalarMinimum = value;
          if (value > this->ScalarMaximum) this->ScalarMaximum = value;
        }
      }
    }
  }

  unsigned char MapScalarToGray(double scalar, double rangeMin, double rangeMax) const
  {
    double t = 0.0;
    if (rangeMax > rangeMin)
    {
      t = (scalar - rangeMin) / (rangeMax - rangeMin);
    }
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    return static_cast<unsigned char>(t * 255.0 + 0.5);
  }

  int ComputePixelOffset(int x, int y) const
  {
    return (y * this->Width + x) * 4;
  }

  vtkImageData* Input;
  int SliceIndex;
  int Width;
  int Height;
  double ScalarMinimum;
  double ScalarMaximum;
  bool UseWindowLevel;
  double ColorWindow;
  double ColorLevel;
  std::vector<unsigned char> Pixels;
};
