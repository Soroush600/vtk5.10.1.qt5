#pragma once

#include "vtkDebugLogger.h"

#include <sstream>
#include <string>

class vtkObjectBase
{
public:
  static vtkObjectBase* New()
  {
    return new vtkObjectBase();
  }

  void Register()
  {
    ++this->ReferenceCount;
    this->LogReferenceCount("Register");
  }

  void UnRegister()
  {
    --this->ReferenceCount;
    this->LogReferenceCount("UnRegister");
    if (this->ReferenceCount <= 0)
    {
      delete this;
    }
  }

  void Delete()
  {
    this->UnRegister();
  }

  int GetReferenceCount() const
  {
    return this->ReferenceCount;
  }

  void SetReferenceCountLogger(vtkDebugLogger* logger)
  {
    this->ReferenceCountLogger = logger;
  }

  vtkDebugLogger* GetReferenceCountLogger() const
  {
    return this->ReferenceCountLogger;
  }

  virtual bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkObjectBase");
  }

protected:
  vtkObjectBase() : ReferenceCount(1), ReferenceCountLogger(0) {}
  virtual ~vtkObjectBase() {}

  virtual std::string GetDebugNameForTrace() const
  {
    return std::string("vtkObjectBase");
  }

  bool StringEquals(const char* a, const char* b) const
  {
    if (!a || !b)
    {
      return false;
    }
    while (*a && *b)
    {
      if (*a != *b)
      {
        return false;
      }
      ++a;
      ++b;
    }
    return *a == *b;
  }

private:
  void LogReferenceCount(const char* operation)
  {
    if (!this->ReferenceCountLogger)
    {
      return;
    }
    std::ostringstream message;
    message << this->GetDebugNameForTrace() << " " << operation
            << " count=" << this->ReferenceCount;
    this->ReferenceCountLogger->Log("refcount", message.str().c_str());
  }

  int ReferenceCount;
  vtkDebugLogger* ReferenceCountLogger;
};
