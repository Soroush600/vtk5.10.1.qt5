#pragma once

#include "vtkObject.h"

const int VTK_REQUEST_NONE = 0;
const int VTK_REQUEST_DATA = 1;
const int VTK_REQUEST_INFORMATION = 2;

class vtkPipelineRequest : public vtkObject
{
public:
  vtkPipelineRequest()
    : RequestType(VTK_REQUEST_DATA)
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

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkPipelineRequest") ||
      this->vtkObject::IsA(typeName);
  }

private:
  int RequestType;
};
