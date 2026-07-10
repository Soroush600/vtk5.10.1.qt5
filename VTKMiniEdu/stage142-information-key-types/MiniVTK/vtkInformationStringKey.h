#ifndef MINI_VTK_INFORMATION_STRING_KEY_H
#define MINI_VTK_INFORMATION_STRING_KEY_H

#include "vtkInformation.h"
#include "vtkInformationKey.h"

#include <string>

class vtkInformationStringKey : public vtkInformationKey
{
public:
  vtkInformationStringKey(const char* name, const char* location)
    : vtkInformationKey(name, location)
  {
  }

  void Set(vtkInformation* information, const char* value) const
  {
    if (information)
    {
      information->SetString(this, value);
    }
  }

  const char* Get(const vtkInformation* information, const char* defaultValue = "") const
  {
    return information ? information->GetString(this, defaultValue) : (defaultValue ? defaultValue : "");
  }

  std::string GetValueType() const
  {
    return "string";
  }
};

#endif
