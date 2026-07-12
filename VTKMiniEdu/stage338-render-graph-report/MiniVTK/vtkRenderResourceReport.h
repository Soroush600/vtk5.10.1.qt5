#pragma once

#include <sstream>
#include <string>

class vtkRenderResourceReport
{
public:
  vtkRenderResourceReport()
    : BufferCount(0),
      VertexArrayCount(0),
      TextureCount(0),
      ShaderProgramCount(0),
      FramebufferCount(0)
  {
  }

  void SetBufferCount(int count) { this->BufferCount = this->ClampCount(count); }
  int GetBufferCount() const { return this->BufferCount; }

  void SetVertexArrayCount(int count) { this->VertexArrayCount = this->ClampCount(count); }
  int GetVertexArrayCount() const { return this->VertexArrayCount; }

  void SetTextureCount(int count) { this->TextureCount = this->ClampCount(count); }
  int GetTextureCount() const { return this->TextureCount; }

  void SetShaderProgramCount(int count) { this->ShaderProgramCount = this->ClampCount(count); }
  int GetShaderProgramCount() const { return this->ShaderProgramCount; }

  void SetFramebufferCount(int count) { this->FramebufferCount = this->ClampCount(count); }
  int GetFramebufferCount() const { return this->FramebufferCount; }

  int GetTotalResourceCount() const
  {
    return this->BufferCount + this->VertexArrayCount + this->TextureCount +
      this->ShaderProgramCount + this->FramebufferCount;
  }

  std::string BuildReport() const
  {
    std::ostringstream report;
    report << "Buffers: " << this->BufferCount
           << "\nVertexArrays: " << this->VertexArrayCount
           << "\nTextures: " << this->TextureCount
           << "\nShaderPrograms: " << this->ShaderProgramCount
           << "\nFramebuffers: " << this->FramebufferCount
           << "\nTotal: " << this->GetTotalResourceCount();
    return report.str();
  }

private:
  int ClampCount(int count) const
  {
    return count < 0 ? 0 : count;
  }

  int BufferCount;
  int VertexArrayCount;
  int TextureCount;
  int ShaderProgramCount;
  int FramebufferCount;
};
