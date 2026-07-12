#pragma once

#include "vtkOpenGLBufferObject.h"
#include "vtkOpenGLFramebufferObject.h"
#include "vtkOpenGLVertexArrayObject.h"
#include "vtkShaderCache.h"
#include "vtkTextureObject.h"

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

  void RegisterVertexArray(const char* name, vtkOpenGLVertexArrayObject* vao)
  {
    const std::string key = name ? name : "";
    this->VertexArrays[key] = vao;
  }

  void RegisterTexture(const char* name, vtkTextureObject* texture)
  {
    const std::string key = name ? name : "";
    this->Textures[key] = texture;
  }

  void RegisterShaderCache(const char* name, vtkShaderCache* cache)
  {
    const std::string key = name ? name : "";
    this->ShaderCaches[key] = cache;
  }

  void RegisterFramebuffer(const char* name, vtkOpenGLFramebufferObject* framebuffer)
  {
    const std::string key = name ? name : "";
    this->Framebuffers[key] = framebuffer;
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
    for (std::map<std::string, vtkOpenGLVertexArrayObject*>::iterator it = this->VertexArrays.begin();
      it != this->VertexArrays.end(); ++it)
    {
      if (it->second)
      {
        it->second->Release();
      }
    }
    for (std::map<std::string, vtkTextureObject*>::iterator it = this->Textures.begin();
      it != this->Textures.end(); ++it)
    {
      if (it->second)
      {
        it->second->ReleaseGraphicsResources();
      }
    }
    for (std::map<std::string, vtkShaderCache*>::iterator it = this->ShaderCaches.begin();
      it != this->ShaderCaches.end(); ++it)
    {
      if (it->second)
      {
        it->second->Clear();
      }
    }
    for (std::map<std::string, vtkOpenGLFramebufferObject*>::iterator it = this->Framebuffers.begin();
      it != this->Framebuffers.end(); ++it)
    {
      if (it->second)
      {
        it->second->ReleaseGraphicsResources();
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
  int GetNumberOfTrackedBuffers() const { return static_cast<int>(this->Buffers.size()); }
  int GetNumberOfTrackedVertexArrays() const { return static_cast<int>(this->VertexArrays.size()); }
  int GetNumberOfTrackedTextures() const { return static_cast<int>(this->Textures.size()); }
  int GetNumberOfTrackedShaderCaches() const { return static_cast<int>(this->ShaderCaches.size()); }
  int GetNumberOfTrackedFramebuffers() const { return static_cast<int>(this->Framebuffers.size()); }
  int GetNumberOfTrackedResources() const
  {
    return this->GetNumberOfTrackedBuffers() +
      this->GetNumberOfTrackedVertexArrays() +
      this->GetNumberOfTrackedTextures() +
      this->GetNumberOfTrackedShaderCaches() +
      this->GetNumberOfTrackedFramebuffers();
  }

private:
  std::map<std::string, vtkOpenGLBufferObject*> Buffers;
  std::map<std::string, vtkOpenGLVertexArrayObject*> VertexArrays;
  std::map<std::string, vtkTextureObject*> Textures;
  std::map<std::string, vtkShaderCache*> ShaderCaches;
  std::map<std::string, vtkOpenGLFramebufferObject*> Framebuffers;
  std::map<std::string, unsigned long> BuildTimes;
  int ReleaseCount;
};
