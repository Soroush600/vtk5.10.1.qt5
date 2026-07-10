#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkExecutive.h"
#include "vtkObject.h"
#include "vtkPolyData.h"
#include "vtkRenderTimer.h"

#include <array>
#include <string>
#include <vector>

class vtkPolyDataAlgorithm : public vtkObject
{
public:
  vtkPolyDataAlgorithm()
    : BuildTime(0),
      ExecuteCount(0)
    , HasUpdateExtent(false)
    , Progress(0.0)
    , AbortExecute(false)
    , ErrorFlag(false)
    , LastError()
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

  void SetNumberOfOutputPorts(int count)
  {
    if (count < 0)
    {
      return;
    }
    this->OutputPorts.resize(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
    {
      this->OutputPorts[static_cast<size_t>(i)].SetProducer(this, i);
    }
    this->Modified();
  }

  int GetNumberOfOutputPorts() const
  {
    return static_cast<int>(this->OutputPorts.size());
  }

  bool IsSourceAlgorithm() const
  {
    return this->GetNumberOfInputConnectionsTotal() == 0 &&
      this->GetNumberOfOutputPorts() > 0;
  }

  bool IsFilterAlgorithm() const
  {
    return this->GetNumberOfInputConnectionsTotal() > 0 &&
      this->GetNumberOfOutputPorts() > 0;
  }

  bool IsSinkAlgorithm() const
  {
    return this->GetNumberOfInputConnectionsTotal() > 0 &&
      this->GetNumberOfOutputPorts() == 0;
  }

  const char* GetAlgorithmRoleName() const
  {
    if (this->IsSourceAlgorithm())
    {
      return "source";
    }
    if (this->IsFilterAlgorithm())
    {
      return "filter";
    }
    if (this->IsSinkAlgorithm())
    {
      return "sink";
    }
    return "algorithm";
  }

  vtkPolyData* GetOutput()
  {
    return &this->Output;
  }

  void SetUpdateExtent(const int extent[6])
  {
    for (int i = 0; i < 6; ++i)
    {
      this->UpdateExtent[static_cast<size_t>(i)] = extent ? extent[i] : 0;
    }
    this->HasUpdateExtent = true;
    this->Modified();
  }

  void ClearUpdateExtent()
  {
    this->HasUpdateExtent = false;
    this->Modified();
  }

  bool GetUpdateExtent(int extent[6]) const
  {
    if (!this->HasUpdateExtent)
    {
      return false;
    }
    for (int i = 0; i < 6; ++i)
    {
      extent[i] = this->UpdateExtent[static_cast<size_t>(i)];
    }
    return true;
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

  int GetNumberOfInputConnectionsTotal() const
  {
    int total = 0;
    for (size_t i = 0; i < this->InputConnections.size(); ++i)
    {
      total += static_cast<int>(this->InputConnections[i].size());
    }
    return total;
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

  vtkRenderTimer* GetRenderTimer()
  {
    return &this->Timer;
  }

  void UpdateInternal()
  {
    this->Timer.StartPipelineUpdate();
    if (!this->IsPipelineOutOfDate())
    {
      if (this->Executive.GetDebugLogger())
      {
        this->Executive.GetDebugLogger()->Log("pipeline", "cache hit");
      }
      this->Timer.EndPipelineUpdate();
      return;
    }
    this->ExecuteDataRequest();
    this->Timer.EndPipelineUpdate();
  }

  void ExecuteDataRequest()
  {
    if (this->Executive.GetDebugLogger())
    {
      this->Executive.GetDebugLogger()->Log("pipeline", "execute RequestData");
    }
    this->UpdateProgress(0.0);
    this->RequestData();
    this->BuildTime = this->NextTime();
    ++this->ExecuteCount;
    this->UpdateProgress(1.0);
  }

  unsigned long GetBuildTime() const
  {
    return this->BuildTime;
  }

  unsigned long GetExecuteTime() const
  {
    return this->BuildTime;
  }

  unsigned long GetAlgorithmMTime() const
  {
    return this->GetMTime();
  }

  unsigned long GetOutputDataMTime() const
  {
    return this->Output.GetMTime();
  }

  bool IsPipelineOutOfDate() const
  {
    const unsigned long inputTime = this->GetInputMTime();
    return this->BuildTime < this->GetMTime() || this->BuildTime < inputTime;
  }

  int GetExecuteCount() const
  {
    return this->ExecuteCount;
  }

  double GetProgress() const
  {
    return this->Progress;
  }

  void SetAbortExecute(bool abort)
  {
    this->AbortExecute = abort;
  }

  bool GetAbortExecute() const
  {
    return this->AbortExecute;
  }

  void ClearAbortExecute()
  {
    this->AbortExecute = false;
  }

  void UpdateProgress(double progress)
  {
    this->Progress = progress;
    this->InvokeEvent(vtkCommand::ProgressEvent, &this->Progress);
  }

  void ReportError(const std::string& message)
  {
    this->ErrorFlag = true;
    this->LastError = message;
    this->InvokeEvent(vtkCommand::ErrorEvent, const_cast<char*>(this->LastError.c_str()));
  }

  bool HasError() const
  {
    return this->ErrorFlag;
  }

  const char* GetLastError() const
  {
    return this->LastError.c_str();
  }

  void ClearError()
  {
    this->ErrorFlag = false;
    this->LastError.clear();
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

  virtual void RequestInformation()
  {
  }

  virtual void RequestUpdateExtent()
  {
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
  bool HasUpdateExtent;
  std::array<int, 6> UpdateExtent;
  double Progress;
  bool AbortExecute;
  bool ErrorFlag;
  std::string LastError;
  std::vector<vtkAlgorithmOutput> OutputPorts;
  vtkExecutive Executive;
  vtkRenderTimer Timer;
  std::vector<std::vector<vtkAlgorithmOutput*> > InputConnections;

  friend class vtkExecutive;
};

inline void vtkExecutive::Update()
{
  ++this->UpdateCount;
  this->Requests.clear();
  if (this->Algorithm)
  {
    if (this->DebugLogger)
    {
      this->DebugLogger->Log("pipeline", "REQUEST_INFORMATION update");
    }
    this->BeginRequest(VTK_REQUEST_INFORMATION, "REQUEST_INFORMATION");
    this->Algorithm->RequestInformation();

    if (this->DebugLogger)
    {
      this->DebugLogger->Log("pipeline", "REQUEST_UPDATE_EXTENT update");
    }
    vtkPipelineRequest* updateExtentRequest =
      this->BeginRequest(VTK_REQUEST_UPDATE_EXTENT, "REQUEST_UPDATE_EXTENT");
    int updateExtent[6] = { 0, 0, 0, 0, 0, 0 };
    if (this->Algorithm->GetUpdateExtent(updateExtent))
    {
      updateExtentRequest->GetInformation()->SetExtent("update-extent", updateExtent);
    }
    this->Algorithm->RequestUpdateExtent();

    if (this->DebugLogger)
    {
      this->DebugLogger->Log("pipeline", "REQUEST_DATA update");
    }
    vtkPipelineRequest* dataRequest = this->BeginRequest(VTK_REQUEST_DATA, "REQUEST_DATA");
    if (this->Algorithm->GetUpdateExtent(updateExtent))
    {
      dataRequest->GetInformation()->SetExtent("update-extent", updateExtent);
    }
    this->Algorithm->Timer.StartPipelineUpdate();
    if (this->Algorithm->IsPipelineOutOfDate())
    {
      this->LastDataRequestExecuted = true;
      this->Algorithm->ExecuteDataRequest();
      this->LastDataRequestAborted = this->Algorithm->GetAbortExecute();
    }
    else
    {
      this->LastDataRequestExecuted = false;
      this->LastDataRequestAborted = false;
      ++this->SkippedDataRequestCount;
      if (this->DebugLogger)
      {
        this->DebugLogger->Log("pipeline", "skip RequestData");
      }
    }
    this->Algorithm->Timer.EndPipelineUpdate();
  }
}
