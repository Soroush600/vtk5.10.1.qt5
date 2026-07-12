#pragma once

#include "vtkPolyDataAlgorithm.h"

#include <array>

class vtkStreamingExtentSource : public vtkPolyDataAlgorithm
{
public:
  vtkStreamingExtentSource()
    : WholeExtent({ { 0, 0, 0, 0, 0, 0 } })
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

protected:
  void RequestData()
  {
    int requestedExtent[6] = { 0, 0, 0, 0, 0, 0 };
    if (!this->GetUpdateExtent(requestedExtent))
    {
      for (int i = 0; i < 6; ++i)
      {
        requestedExtent[i] = this->WholeExtent[static_cast<size_t>(i)];
      }
    }

    for (int i = 0; i < 6; ++i)
    {
      this->GeneratedExtent[static_cast<size_t>(i)] = requestedExtent[i];
    }
    this->HasGeneratedExtent = true;

    this->Output.Clear();
    for (int z = requestedExtent[4]; z <= requestedExtent[5]; ++z)
    {
      for (int y = requestedExtent[2]; y <= requestedExtent[3]; ++y)
      {
        for (int x = requestedExtent[0]; x <= requestedExtent[1]; ++x)
        {
          this->Output.AddPoint(static_cast<double>(x), static_cast<double>(y), static_cast<double>(z));
        }
      }
    }
  }

private:
  std::array<int, 6> WholeExtent;
  bool HasGeneratedExtent;
  std::array<int, 6> GeneratedExtent;
};
