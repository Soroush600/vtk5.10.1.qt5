#pragma once

#include "vtkProperty.h"

class vtkMapper
{
public:
  virtual ~vtkMapper() {}

  virtual bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkMapper");
  }

  virtual void Update() {}
  virtual void Render(vtkProperty* property) = 0;

protected:
  bool StringEquals(const char* a, const char* b) const
  {
    if (!a || !b)
    {
      return false;
    }
    while (*a && *b)
    {
      if (*a != *b)
      {
        return false;
      }
      ++a;
      ++b;
    }
    return *a == *b;
  }
};
