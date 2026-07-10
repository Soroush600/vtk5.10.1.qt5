#ifndef MINI_VTK_INT_ARRAY_H
#define MINI_VTK_INT_ARRAY_H

#include "vtkDataArray.h"

#include <vector>

class vtkIntArray : public vtkDataArray
{
public:
  vtkIntArray()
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

  void InsertNextValue(int value)
  {
    this->Values.push_back(value);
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
    this->Values[this->GetFlatIndex(tuple, component)] = static_cast<int>(value);
  }

  vtkDataArray* NewDeepCopy() const
  {
    vtkIntArray* copy = new vtkIntArray();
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

  std::vector<int> Values;
};

#endif
