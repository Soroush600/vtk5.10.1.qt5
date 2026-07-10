#pragma once

#include "vtkOpenGLBufferObject.h"

#include <map>
#include <string>

class vtkGPUResourceManager
{
public:
  vtkGPUResourceManager()
    : ReleaseCount(0)
  {
  }

  void RegisterBuffer(const char* name, vtkOpenGLBufferObject* buffer)
  {
    const std::string key = name ? name : "";
    this->Buffers[key] = buffer;
    if (this->BuildTimes.find(key) == this->BuildTimes.end())
    {
      this->BuildTimes[key] = 0;
    }
  }

  void UploadBufferIfNeeded(const char* name, const double* values,
    int numberOfTuples, int numberOfComponents, unsigned long sourceTime)
  {
    const std::string key = name ? name : "";
    vtkOpenGLBufferObject* buffer = this->Buffers[key];
    if (!buffer)
    {
      return;
    }
    if (this->BuildTimes[key] >= sourceTime)
    {
      return;
    }
    buffer->Upload(values, numberOfTuples, numberOfComponents);
    this->BuildTimes[key] = sourceTime;
  }

  unsigned long GetResourceBuildTime(const char* name) const
  {
    const std::string key = name ? name : "";
    std::map<std::string, unsigned long>::const_iterator found = this->BuildTimes.find(key);
    return found == this->BuildTimes.end() ? 0 : found->second;
  }

  void ReleaseAll()
  {
    for (std::map<std::string, vtkOpenGLBufferObject*>::iterator it = this->Buffers.begin();
      it != this->Buffers.end(); ++it)
    {
      if (it->second)
      {
        it->second->Release();
      }
    }
    for (std::map<std::string, unsigned long>::iterator it = this->BuildTimes.begin();
      it != this->BuildTimes.end(); ++it)
    {
      it->second = 0;
    }
    ++this->ReleaseCount;
  }

  int GetReleaseCount() const { return this->ReleaseCount; }

private:
  std::map<std::string, vtkOpenGLBufferObject*> Buffers;
  std::map<std::string, unsigned long> BuildTimes;
  int ReleaseCount;
};
