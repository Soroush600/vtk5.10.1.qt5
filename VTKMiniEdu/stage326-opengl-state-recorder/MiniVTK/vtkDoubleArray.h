#ifndef MINI_VTK_DOUBLE_ARRAY_H
#define MINI_VTK_DOUBLE_ARRAY_H

#include "vtkDataArray.h"

#include <vector>

class vtkDoubleArray : public vtkDataArray
{
public:
  vtkDoubleArray()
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
    this->Values.push_back(value);
  }

  void InsertNextTuple3(double x, double y, double z)
  {
    if (this->NumberOfComponents != 3)
    {
      this->SetNumberOfComponents(3);
    }
    this->Values.push_back(x);
    this->Values.push_back(y);
    this->Values.push_back(z);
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
    this->Values[this->GetFlatIndex(tuple, component)] = value;
  }

  vtkDataArray* NewDeepCopy() const
  {
    vtkDoubleArray* copy = new vtkDoubleArray();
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

  std::vector<double> Values;
};

#endif
