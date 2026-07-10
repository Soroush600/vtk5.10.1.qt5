#pragma once

#include "vtkPolyDataMapper.h"

class vtkActor
{
public:
  vtkActor() : Mapper(0) {}

  void SetMapper(vtkPolyDataMapper* mapper) { this->Mapper = mapper; }
  vtkPolyDataMapper* GetMapper() const { return this->Mapper; }

  void Render()
  {
    if (this->Mapper)
    {
      this->Mapper->Render();
    }
  }

private:
  vtkPolyDataMapper* Mapper;
};

