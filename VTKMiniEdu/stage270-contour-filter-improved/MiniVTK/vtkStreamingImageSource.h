#pragma once

#include "vtkImageData.h"
#include "vtkObject.h"

#include <array>

class vtkStreamingImageSource : public vtkObject
{
public:
  vtkStreamingImageSource()
    : WholeExtent({ { 0, 0, 0, 0, 0, 0 } })
    , HasUpdateExtent(false)
    , UpdateExtent({ { 0, 0, 0, 0, 0, 0 } })
    , HasGeneratedExtent(false)
    , GeneratedExtent({ { 0, 0, 0, 0, 0, 0 } })
  {
  }

  void SetWholeExtent(const int extent[6])
  {
    for (int i = 0; i < 6; ++i)
    {
      this->WholeExtent[static_cast<size_t>(i)] = extent ? extent[i] : 0;
    }
    this->Modified();
  }

  void SetUpdateExtent(const int extent[6])
  {
    for (int i = 0; i < 6; ++i)
    {
      this->UpdateExtent[static_cast<size_t>(i)] = extent ? extent[i] : 0;
    }
    this->HasUpdateExtent = true;
    this->Modified();
  }

  void ClearUpdateExtent()
  {
    this->HasUpdateExtent = false;
    this->Modified();
  }

  void Update()
  {
    int requestedExtent[6] = { 0, 0, 0, 0, 0, 0 };
    for (int i = 0; i < 6; ++i)
    {
      requestedExtent[i] = this->HasUpdateExtent ?
        this->UpdateExtent[static_cast<size_t>(i)] :
        this->WholeExtent[static_cast<size_t>(i)];
      this->GeneratedExtent[static_cast<size_t>(i)] = requestedExtent[i];
    }
    this->HasGeneratedExtent = true;

    const int xDim = requestedExtent[1] - requestedExtent[0] + 1;
    const int yDim = requestedExtent[3] - requestedExtent[2] + 1;
    const int zDim = requestedExtent[5] - requestedExtent[4] + 1;
    this->Output.AllocateScalars(xDim, yDim, zDim);

    for (int z = 0; z < zDim; ++z)
    {
      for (int y = 0; y < yDim; ++y)
      {
        for (int x = 0; x < xDim; ++x)
        {
          const int globalX = requestedExtent[0] + x;
          const int globalY = requestedExtent[2] + y;
          const int globalZ = requestedExtent[4] + z;
          this->Output.SetScalarValue(x, y, z,
            static_cast<double>(globalX * 100 + globalY * 10 + globalZ));
        }
      }
    }
  }

  vtkImageData* GetOutput()
  {
    return &this->Output;
  }

  bool GetLastGeneratedExtent(int extent[6]) const
  {
    if (!this->HasGeneratedExtent)
    {
      return false;
    }
    for (int i = 0; i < 6; ++i)
    {
      extent[i] = this->GeneratedExtent[static_cast<size_t>(i)];
    }
    return true;
  }

private:
  std::array<int, 6> WholeExtent;
  bool HasUpdateExtent;
  std::array<int, 6> UpdateExtent;
  bool HasGeneratedExtent;
  std::array<int, 6> GeneratedExtent;
  vtkImageData Output;
};
