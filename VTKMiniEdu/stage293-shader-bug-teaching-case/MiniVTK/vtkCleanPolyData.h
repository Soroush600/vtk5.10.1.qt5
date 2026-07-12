#pragma once

#include "vtkPolyDataAlgorithm.h"

#include <map>
#include <tuple>
#include <vector>

class vtkCleanPolyData : public vtkPolyDataAlgorithm
{
public:
  vtkCleanPolyData()
    : Input(0)
  {
  }

  void SetInputData(vtkPolyData* input)
  {
    if (this->Input != input)
    {
      this->Input = input;
      this->Modified();
    }
  }

  vtkPolyData* GetInput() const { return this->Input; }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (!this->Input)
    {
      return;
    }

    std::map<std::tuple<double, double, double>, int> pointMap;
    std::vector<int> remap(static_cast<size_t>(this->Input->GetNumberOfPoints()), -1);

    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = this->Input->GetPoint(i);
      const std::tuple<double, double, double> key(point.x, point.y, point.z);
      std::map<std::tuple<double, double, double>, int>::iterator found = pointMap.find(key);
      if (found == pointMap.end())
      {
        const int id = this->Output.AddPoint(point.x, point.y, point.z);
        pointMap[key] = id;
        remap[static_cast<size_t>(i)] = id;
      }
      else
      {
        remap[static_cast<size_t>(i)] = found->second;
      }
    }

    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = this->Input->GetTriangle(i);
      this->Output.AddTriangle(
        remap[static_cast<size_t>(triangle[0])],
        remap[static_cast<size_t>(triangle[1])],
        remap[static_cast<size_t>(triangle[2])]);
    }
  }

  unsigned long GetInputMTime() const
  {
    return this->Input ? this->Input->GetMTime() : 0;
  }

private:
  vtkPolyData* Input;
};
