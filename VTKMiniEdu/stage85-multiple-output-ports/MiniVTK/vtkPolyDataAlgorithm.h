#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkExecutive.h"
#include "vtkObject.h"
#include "vtkPolyData.h"

#include <vector>

class vtkPolyDataAlgorithm : public vtkObject
{
public:
  vtkPolyDataAlgorithm()
    : BuildTime(0),
      ExecuteCount(0)
  {
    this->OutputPorts.push_back(vtkAlgorithmOutput());
    this->OutputPorts[0].SetProducer(this, 0);
    this->Executive.SetAlgorithm(this);
  }

  virtual ~vtkPolyDataAlgorithm() {}

  vtkAlgorithmOutput* GetOutputPort()
  {
    return this->GetOutputPort(0);
  }

  vtkAlgorithmOutput* GetOutputPort(int port)
  {
    if (port < 0 || port >= static_cast<int>(this->OutputPorts.size()))
    {
      return 0;
    }
    return &this->OutputPorts[static_cast<size_t>(port)];
  }

  vtkAlgorithmOutput* AddOutputPort()
  {
    const int index = static_cast<int>(this->OutputPorts.size());
    this->OutputPorts.push_back(vtkAlgorithmOutput());
    this->OutputPorts.back().SetProducer(this, index);
    this->Modified();
    return &this->OutputPorts.back();
  }

  int GetNumberOfOutputPorts() const
  {
    return static_cast<int>(this->OutputPorts.size());
  }

  vtkPolyData* GetOutput()
  {
    return &this->Output;
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    this->SetInputConnection(0, input);
  }

  void SetInputConnection(int port, vtkAlgorithmOutput* input)
  {
    if (port < 0)
    {
      return;
    }
    this->EnsureInputPort(port);
    this->InputConnections[static_cast<size_t>(port)].clear();
    if (input)
    {
      this->InputConnections[static_cast<size_t>(port)].push_back(input);
    }
    this->Modified();
  }

  void AddInputConnection(int port, vtkAlgorithmOutput* input)
  {
    if (port < 0 || !input)
    {
      return;
    }
    this->EnsureInputPort(port);
    this->InputConnections[static_cast<size_t>(port)].push_back(input);
    this->Modified();
  }

  int GetNumberOfInputPorts() const
  {
    return static_cast<int>(this->InputConnections.size());
  }

  int GetNumberOfInputConnections(int port) const
  {
    if (port < 0 || port >= static_cast<int>(this->InputConnections.size()))
    {
      return 0;
    }
    return static_cast<int>(this->InputConnections[static_cast<size_t>(port)].size());
  }

  vtkAlgorithmOutput* GetInputConnection(int port, int index) const
  {
    if (port < 0 || port >= static_cast<int>(this->InputConnections.size()))
    {
      return 0;
    }
    const std::vector<vtkAlgorithmOutput*>& connections =
      this->InputConnections[static_cast<size_t>(port)];
    if (index < 0 || index >= static_cast<int>(connections.size()))
    {
      return 0;
    }
    return connections[static_cast<size_t>(index)];
  }

  void Update()
  {
    this->Executive.Update();
  }

  vtkExecutive* GetExecutive()
  {
    return &this->Executive;
  }

  void UpdateInternal()
  {
    const unsigned long inputTime = this->GetInputMTime();
    if (this->BuildTime >= this->GetMTime() && this->BuildTime >= inputTime)
    {
      return;
    }
    this->RequestData();
    this->BuildTime = this->NextTime();
    ++this->ExecuteCount;
  }

  unsigned long GetBuildTime() const
  {
    return this->BuildTime;
  }

  int GetExecuteCount() const
  {
    return this->ExecuteCount;
  }

protected:
  void EnsureInputPort(int port)
  {
    const size_t requiredSize = static_cast<size_t>(port + 1);
    if (this->InputConnections.size() < requiredSize)
    {
      this->InputConnections.resize(requiredSize);
    }
  }

  virtual void RequestData() = 0;
  virtual unsigned long GetInputMTime() const
  {
    return 0;
  }

  vtkPolyData Output;

private:
  unsigned long BuildTime;
  int ExecuteCount;
  std::vector<vtkAlgorithmOutput> OutputPorts;
  vtkExecutive Executive;
  std::vector<std::vector<vtkAlgorithmOutput*> > InputConnections;
};

inline void vtkExecutive::Update()
{
  ++this->UpdateCount;
  this->LastRequest.SetRequestType(VTK_REQUEST_DATA);
  this->LastRequest.GetInformation()->Clear();
  this->LastRequest.GetInformation()->SetString("request-name", "REQUEST_DATA");
  if (this->Algorithm)
  {
    this->Algorithm->UpdateInternal();
  }
}
