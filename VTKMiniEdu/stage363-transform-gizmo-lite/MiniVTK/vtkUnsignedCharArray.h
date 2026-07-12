#ifndef MINI_VTK_UNSIGNED_CHAR_ARRAY_H
#define MINI_VTK_UNSIGNED_CHAR_ARRAY_H

#include "vtkDataArray.h"

#include <vector>

class vtkUnsignedCharArray : public vtkDataArray
{
public:
  vtkUnsignedCharArray()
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
    this->Values.push_back(this->Clamp(value));
  }

  void InsertNextTuple4(int r, int g, int b, int a)
  {
    if (this->NumberOfComponents != 4)
    {
      this->SetNumberOfComponents(4);
    }
    this->Values.push_back(this->Clamp(r));
    this->Values.push_back(this->Clamp(g));
    this->Values.push_back(this->Clamp(b));
    this->Values.push_back(this->Clamp(a));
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
    this->Values[this->GetFlatIndex(tuple, component)] = this->Clamp(static_cast<int>(value));
  }

  vtkDataArray* NewDeepCopy() const
  {
    vtkUnsignedCharArray* copy = new vtkUnsignedCharArray();
    copy->Name = this->Name;
    copy->NumberOfComponents = this->NumberOfComponents;
    copy->Values = this->Values;
    return copy;
  }

private:
  unsigned char Clamp(int value) const
  {
    if (value < 0)
    {
      return 0;
    }
    if (value > 255)
    {
      return 255;
    }
    return static_cast<unsigned char>(value);
  }

  size_t GetFlatIndex(int tuple, int component) const
  {
    return static_cast<size_t>(tuple * this->NumberOfComponents + component);
  }

  std::vector<unsigned char> Values;
};

#endif
