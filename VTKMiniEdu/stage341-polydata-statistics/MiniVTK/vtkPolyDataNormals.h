#pragma once

#include "vtkPolyDataAlgorithm.h"

#include <vector>

class vtkPolyDataNormals : public vtkPolyDataAlgorithm
{
public:
  static vtkPolyDataNormals* New()
  {
    return new vtkPolyDataNormals();
  }

  vtkPolyDataNormals() : Input(0) {}

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
    this->vtkPolyDataAlgorithm::SetInputConnection(0, 0);
    this->Modified();
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    this->vtkPolyDataAlgorithm::SetInputConnection(input);
    this->Input = 0;
  }

  void SetInputConnection(int port, vtkAlgorithmOutput* input)
  {
    this->vtkPolyDataAlgorithm::SetInputConnection(port, input);
    if (port == 0)
    {
      this->Input = 0;
    }
  }

protected:
  unsigned long GetInputMTime() const
  {
    vtkAlgorithmOutput* inputConnection = this->GetInputConnection(0, 0);
    if (inputConnection && inputConnection->GetProducer())
    {
      return inputConnection->GetProducer()->GetMTime() >
          inputConnection->GetProducer()->GetBuildTime()
        ? inputConnection->GetProducer()->GetMTime()
        : inputConnection->GetProducer()->GetBuildTime();
    }
    return 0;
  }

  void RequestData()
  {
    this->Output.Clear();
    vtkPolyData* input = this->Input;
    vtkAlgorithmOutput* inputConnection = this->GetInputConnection(0, 0);
    if (inputConnection && inputConnection->GetProducer())
    {
      inputConnection->GetProducer()->Update();
      input = inputConnection->GetProducer()->GetOutput();
    }

    if (!input)
    {
      return;
    }

    for (int i = 0; i < input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 p = input->GetPoint(i);
      this->Output.AddPoint(p.x, p.y, p.z);
    }

    for (int i = 0; i < input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = input->GetTriangle(i);
      this->Output.AddTriangle(tri[0], tri[1], tri[2]);
    }

    std::vector<vtkVec3> sums(static_cast<size_t>(input->GetNumberOfPoints()), vtkMakeVec3(0.0, 0.0, 0.0));
    for (int i = 0; i < input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = input->GetTriangle(i);
      const vtkVec3 a = input->GetPoint(tri[0]);
      const vtkVec3 b = input->GetPoint(tri[1]);
      const vtkVec3 c = input->GetPoint(tri[2]);
      const vtkVec3 edge1 = vtkSubtract(b, a);
      const vtkVec3 edge2 = vtkSubtract(c, a);
      const vtkVec3 faceNormal = vtkNormalize(vtkCross(edge1, edge2));
      for (int j = 0; j < 3; ++j)
      {
        const int id = tri[static_cast<size_t>(j)];
        sums[static_cast<size_t>(id)] = vtkAdd(sums[static_cast<size_t>(id)], faceNormal);
      }
    }

    for (size_t i = 0; i < sums.size(); ++i)
    {
      this->Output.AddPointNormal(vtkNormalize(sums[i]));
    }
  }

private:
  vtkPolyData* Input;
};
