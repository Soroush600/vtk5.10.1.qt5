#pragma once

#include "vtkPolyDataMapper.h"
#include "vtkProperty.h"

class vtkActor
{
public:
  vtkActor() : Mapper(0) {}
  void SetMapper(vtkPolyDataMapper* mapper) { this->Mapper = mapper; }
  vtkPolyDataMapper* GetMapper() const { return this->Mapper; }
  vtkProperty* GetProperty() { return &this->Property; }

  void Render()
  {
    if (this->Mapper)
    {
      this->Mapper->Render(&this->Property);
    }
  }

private:
  vtkPolyDataMapper* Mapper;
  vtkProperty Property;
};
