#ifndef MINI_VTK_INFORMATION_DOUBLE_VECTOR_KEY_H
#define MINI_VTK_INFORMATION_DOUBLE_VECTOR_KEY_H

#include "vtkInformation.h"
#include "vtkInformationKey.h"

#include <string>

class vtkInformationDoubleVectorKey : public vtkInformationKey
{
public:
  vtkInformationDoubleVectorKey(const char* name, const char* location, int length)
    : vtkInformationKey(name, location)
    , Length(length < 0 ? 0 : length)
  {
  }

  void Set(vtkInformation* information, const double* values) const
  {
    if (information)
    {
      information->SetDoubleVector(this, values, this->Length);
    }
  }

  void Get(const vtkInformation* information, double* output, const double* defaultValue) const
  {
    if (!output)
    {
      return;
    }
    if (information)
    {
      information->GetDoubleVector(this, output, defaultValue, this->Length);
      return;
    }
    for (int i = 0; i < this->Length; ++i)
    {
      output[i] = defaultValue ? defaultValue[i] : 0.0;
    }
  }

  int GetLength() const
  {
    return this->Length;
  }

  std::string GetValueType() const
  {
    return "double-vector";
  }

private:
  int Length;
};

#endif
