#pragma once

#include "vtkPolyData.h"
#include "vtkPolyDataMapper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

class vtkPipelineCaseStudy
{
public:
  void BuildSphereNormalsPipeline()
  {
    this->Source.SetRadius(1.0);
    this->Source.SetThetaResolution(8);
    this->Source.SetPhiResolution(4);
    this->Filter.SetInputConnection(this->Source.GetOutputPort());
    this->Mapper.SetInputConnection(this->Filter.GetOutputPort());
  }

  void Update()
  {
    this->Mapper.Update();
  }

  vtkSphereSource* GetSource()
  {
    return &this->Source;
  }

  vtkPolyDataNormals* GetFilter()
  {
    return &this->Filter;
  }

  vtkPolyDataMapper* GetMapper()
  {
    return &this->Mapper;
  }

  vtkPolyData* GetOutput()
  {
    return this->Filter.GetOutput();
  }

private:
  vtkSphereSource Source;
  vtkPolyDataNormals Filter;
  vtkPolyDataMapper Mapper;
};
