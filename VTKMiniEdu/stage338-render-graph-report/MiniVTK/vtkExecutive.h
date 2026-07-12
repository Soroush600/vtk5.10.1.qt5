#pragma once

#include "vtkDebugLogger.h"
#include "vtkPipelineRequest.h"

#include <vector>

class vtkPolyDataAlgorithm;

class vtkExecutive
{
public:
  vtkExecutive()
    : Algorithm(0)
    , UpdateCount(0)
    , LastRequest()
    , DebugLogger(0)
    , LastDataRequestExecuted(false)
    , SkippedDataRequestCount(0)
    , LastDataRequestAborted(false)
  {
    this->LastRequest.SetRequestType(VTK_REQUEST_NONE);
  }

  void SetAlgorithm(vtkPolyDataAlgorithm* algorithm)
  {
    this->Algorithm = algorithm;
  }

  vtkPolyDataAlgorithm* GetAlgorithm() const
  {
    return this->Algorithm;
  }

  int GetUpdateCount() const
  {
    return this->UpdateCount;
  }

  int GetLastRequestType() const
  {
    return this->LastRequest.GetRequestType();
  }

  const vtkPipelineRequest& GetLastRequest() const
  {
    return this->LastRequest;
  }

  const vtkPipelineRequest* GetRequest(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Requests.size()))
    {
      return 0;
    }
    return &this->Requests[static_cast<size_t>(index)];
  }

  int GetNumberOfRequests() const
  {
    return static_cast<int>(this->Requests.size());
  }

  int GetRequestType(int index) const
  {
    const vtkPipelineRequest* request = this->GetRequest(index);
    return request ? request->GetRequestType() : VTK_REQUEST_NONE;
  }

  const char* GetRequestName(int index) const
  {
    const vtkPipelineRequest* request = this->GetRequest(index);
    return request ? request->GetInformation()->GetString("request-name", "") : "";
  }

  void SetDebugLogger(vtkDebugLogger* logger)
  {
    this->DebugLogger = logger;
  }

  vtkDebugLogger* GetDebugLogger() const
  {
    return this->DebugLogger;
  }

  bool GetLastDataRequestExecuted() const
  {
    return this->LastDataRequestExecuted;
  }

  int GetSkippedDataRequestCount() const
  {
    return this->SkippedDataRequestCount;
  }

  bool GetLastDataRequestAborted() const
  {
    return this->LastDataRequestAborted;
  }

  void Update();

private:
  vtkPipelineRequest* BeginRequest(int requestType, const char* requestName)
  {
    vtkPipelineRequest request;
    request.SetRequestType(requestType);
    request.GetInformation()->Clear();
    request.GetInformation()->SetString("request-name", requestName);
    this->Requests.push_back(request);
    this->LastRequest = request;
    return &this->Requests.back();
  }

  vtkPolyDataAlgorithm* Algorithm;
  int UpdateCount;
  vtkPipelineRequest LastRequest;
  std::vector<vtkPipelineRequest> Requests;
  vtkDebugLogger* DebugLogger;
  bool LastDataRequestExecuted;
  int SkippedDataRequestCount;
  bool LastDataRequestAborted;
};
