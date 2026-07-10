#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkMapper.h"
#include "vtkPolyDataAlgorithm.h"
#include "vtkPolyData.h"

class vtkPolyDataMapper : public vtkMapper
{
public:
  vtkPolyDataMapper() : Input(0), InputConnection(0) {}

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkPolyDataMapper") ||
      this->vtkMapper::IsA(typeName);
  }

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
    this->InputConnection = 0;
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    this->InputConnection = input;
    this->Input = 0;
  }

  vtkPolyData* GetInput() const { return this->Input; }
  vtkAlgorithmOutput* GetInputConnection() const { return this->InputConnection; }

  void Update()
  {
    if (this->InputConnection && this->InputConnection->GetProducer())
    {
      this->InputConnection->GetProducer()->Update();
      this->Input = this->InputConnection->GetProducer()->GetOutput();
    }
  }

  void Render(vtkProperty* property)
  {
    (void)property;
    this->Update();
  }

protected:
  vtkPolyData* Input;
  vtkAlgorithmOutput* InputConnection;
};
