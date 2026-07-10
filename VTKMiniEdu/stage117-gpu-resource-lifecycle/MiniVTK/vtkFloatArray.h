#ifndef MINI_VTK_FLOAT_ARRAY_H
#define MINI_VTK_FLOAT_ARRAY_H

#include "vtkDataArray.h"

#include <vector>

class vtkFloatArray : public vtkDataArray
{
public:
  vtkFloatArray()
    : vtkDataArray()
    , Values()
  {
  }

  int GetNumberOfTuples() const
  {
    if (this->NumberOfComponents <= 0)
    {
      return 0;
    }
    return static_cast<int>(this->Values.size()) / this->NumberOfComponents;
  }

  void InsertNextValue(double value)
  {
    this->Values.push_back(static_cast<float>(value));
  }

  void InsertNextTuple3(double x, double y, double z)
  {
    if (this->NumberOfComponents != 3)
    {
      this->SetNumberOfComponents(3);
    }
    this->Values.push_back(static_cast<float>(x));
    this->Values.push_back(static_cast<float>(y));
    this->Values.push_back(static_cast<float>(z));
  }

  void InsertNextTuple2(double x, double y)
  {
    if (this->NumberOfComponents != 2)
    {
      this->SetNumberOfComponents(2);
    }
    this->Values.push_back(static_cast<float>(x));
    this->Values.push_back(static_cast<float>(y));
  }

  double GetValue(int index) const
  {
    return this->Values[static_cast<size_t>(index)];
  }

  double GetComponent(int tuple, int component) const
  {
    return this->Values[this->GetFlatIndex(tuple, component)];
  }

  void SetComponent(int tuple, int component, double value)
  {
    this->Values[this->GetFlatIndex(tuple, component)] = static_cast<float>(value);
  }

  vtkDataArray* NewDeepCopy() const
  {
    vtkFloatArray* copy = new vtkFloatArray();
    copy->Name = this->Name;
    copy->NumberOfComponents = this->NumberOfComponents;
    copy->Values = this->Values;
    return copy;
  }

private:
  size_t GetFlatIndex(int tuple, int component) const
  {
    return static_cast<size_t>(tuple * this->NumberOfComponents + component);
  }

  std::vector<float> Values;
};

#endif
