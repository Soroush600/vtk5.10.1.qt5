#ifndef MINI_VTK_INFORMATION_INTEGER_KEY_H
#define MINI_VTK_INFORMATION_INTEGER_KEY_H

#include "vtkInformation.h"
#include "vtkInformationKey.h"

#include <string>

class vtkInformationIntegerKey : public vtkInformationKey
{
public:
  vtkInformationIntegerKey(const char* name, const char* location)
    : vtkInformationKey(name, location)
  {
  }

  void Set(vtkInformation* information, int value) const
  {
    if (information)
    {
      information->SetInteger(this, value);
    }
  }

  int Get(const vtkInformation* information, int defaultValue = 0) const
  {
    return information ? information->GetInteger(this, defaultValue) : defaultValue;
  }

  std::string GetValueType() const
  {
    return "integer";
  }
};

#endif
