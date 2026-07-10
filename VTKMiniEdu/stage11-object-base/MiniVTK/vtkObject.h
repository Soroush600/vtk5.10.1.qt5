#pragma once

#include "vtkObjectBase.h"

class vtkObject : public vtkObjectBase
{
public:
  static vtkObject* New()
  {
    return new vtkObject();
  }

  void Modified()
  {
    this->MTime = this->NextTime();
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

protected:
  vtkObject() : MTime(this->NextTime()) {}
  virtual ~vtkObject() {}

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 0;
    return ++globalTime;
  }

private:
  unsigned long MTime;
};

