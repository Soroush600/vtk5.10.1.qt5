#pragma once

#include "vtkInformation.h"
#include "vtkObject.h"

const int VTK_REQUEST_NONE = 0;
const int VTK_REQUEST_DATA = 1;
const int VTK_REQUEST_INFORMATION = 2;
const int VTK_REQUEST_UPDATE_EXTENT = 3;

class vtkPipelineRequest : public vtkObject
{
public:
  vtkPipelineRequest()
    : RequestType(VTK_REQUEST_DATA)
    , Information()
  {
  }

  void SetRequestType(int requestType)
  {
    if (this->RequestType == requestType)
    {
      return;
    }
    this->RequestType = requestType;
    this->Modified();
  }

  int GetRequestType() const
  {
    return this->RequestType;
  }

  vtkInformation* GetInformation()
  {
    return &this->Information;
  }

  const vtkInformation* GetInformation() const
  {
    return &this->Information;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkPipelineRequest") ||
      this->vtkObject::IsA(typeName);
  }

private:
  int RequestType;
  vtkInformation Information;
};
