#pragma once

#include "vtkDebugLogger.h"

#include <sstream>
#include <string>

class vtkOpenGLErrorChecker
{
public:
  enum ErrorCode
  {
    NoError = 0,
    InvalidEnum = 0x0500,
    InvalidValue = 0x0501,
    InvalidOperation = 0x0502,
    OutOfMemory = 0x0505
  };

  vtkOpenGLErrorChecker()
    : LastError(NoError),
      Logger(0),
      CheckCount(0)
  {
  }

  void SetLogger(vtkDebugLogger* logger)
  {
    this->Logger = logger;
  }

  vtkDebugLogger* GetLogger() const
  {
    return this->Logger;
  }

  bool CheckNoError(const char* operation)
  {
    ++this->CheckCount;
    if (this->LastError != NoError)
    {
      this->LogError(operation ? operation : this->LastOperation.c_str());
      return false;
    }
    return true;
  }

  void RecordError(ErrorCode code, const char* operation)
  {
    this->LastError = code;
    this->LastOperation = operation ? operation : "";
    this->LastMessage = this->BuildMessage(code, this->LastOperation.c_str());
    this->LogError(this->LastOperation.c_str());
  }

  void Clear()
  {
    this->LastError = NoError;
    this->LastOperation.clear();
    this->LastMessage.clear();
  }

  bool HasError() const
  {
    return this->LastError != NoError;
  }

  ErrorCode GetLastErrorCode() const
  {
    return this->LastError;
  }

  std::string GetLastOperation() const
  {
    return this->LastOperation;
  }

  std::string GetLastErrorMessage() const
  {
    return this->LastMessage;
  }

  int GetCheckCount() const
  {
    return this->CheckCount;
  }

  static const char* GetErrorName(ErrorCode code)
  {
    switch (code)
    {
      case NoError:
        return "GL_NO_ERROR";
      case InvalidEnum:
        return "GL_INVALID_ENUM";
      case InvalidValue:
        return "GL_INVALID_VALUE";
      case InvalidOperation:
        return "GL_INVALID_OPERATION";
      case OutOfMemory:
        return "GL_OUT_OF_MEMORY";
      default:
        return "GL_UNKNOWN_ERROR";
    }
  }

private:
  std::string BuildMessage(ErrorCode code, const char* operation) const
  {
    std::ostringstream stream;
    stream << vtkOpenGLErrorChecker::GetErrorName(code);
    if (operation && operation[0])
    {
      stream << " after " << operation;
    }
    return stream.str();
  }

  void LogError(const char* operation)
  {
    if (!this->Logger || this->LastError == NoError)
    {
      return;
    }
    this->LastMessage = this->BuildMessage(this->LastError, operation);
    this->Logger->Log("opengl-error", this->LastMessage.c_str());
  }

  ErrorCode LastError;
  vtkDebugLogger* Logger;
  int CheckCount;
  std::string LastOperation;
  std::string LastMessage;
};
