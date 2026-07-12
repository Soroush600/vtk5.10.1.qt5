#pragma once

#include "vtkGPUResourceManager.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkRenderPassCollection.h"

#include <sstream>
#include <string>

class vtkOpenGLDebugViewer
{
public:
  vtkOpenGLDebugViewer()
    : ReportCount(0)
  {
  }

  std::string BuildFrameReport(vtkOpenGLPolyDataMapper* mapper,
    vtkRenderPassCollection* passes,
    vtkGPUResourceManager* resources)
  {
    std::ostringstream stream;
    stream << "OpenGL 调试视图\n";
    stream << "Frame Resources\n";

    if (mapper)
    {
      stream << "Shader: " << (mapper->GetShaderProgram()->GetLinked() ? "linked" : "not-linked") << "\n";
      stream << "VertexBuffer tuples=" << mapper->GetVertexBuffer()->GetNumberOfTuples() << "\n";
      stream << "NormalBuffer tuples=" << mapper->GetNormalBuffer()->GetNumberOfTuples() << "\n";
      stream << "LineBuffer tuples=" << mapper->GetLineVertexBuffer()->GetNumberOfTuples() << "\n";
      stream << "PointBuffer tuples=" << mapper->GetPointVertexBuffer()->GetNumberOfTuples() << "\n";
      stream << "VAO bound=" << (mapper->GetVertexArrayObject()->GetIsBound() ? "true" : "false") << "\n";
      stream << "Texture: present=" << (mapper->GetTexture() ? "true" : "false") << "\n";
      stream << "MappedVertices=" << mapper->GetNumberOfMappedVertexIds() << "\n";
      stream << "DrawCalls=" << mapper->GetDrawCallCount() << "\n";
    }
    else
    {
      stream << "Mapper: null\n";
    }

    if (passes)
    {
      stream << "Passes: total=" << passes->GetNumberOfPasses()
        << " opaque=" << passes->GetNumberOfPasses(vtkRenderPassCollection::OpaquePass)
        << " translucent=" << passes->GetNumberOfPasses(vtkRenderPassCollection::TranslucentPass)
        << " overlay=" << passes->GetNumberOfPasses(vtkRenderPassCollection::OverlayPass)
        << "\n";
    }
    else
    {
      stream << "Passes: null\n";
    }

    if (resources)
    {
      stream << "Resources: total=" << resources->GetNumberOfTrackedResources()
        << " buffers=" << resources->GetNumberOfTrackedBuffers()
        << " vaos=" << resources->GetNumberOfTrackedVertexArrays()
        << " textures=" << resources->GetNumberOfTrackedTextures()
        << " shaderCaches=" << resources->GetNumberOfTrackedShaderCaches()
        << " fbos=" << resources->GetNumberOfTrackedFramebuffers()
        << "\n";
    }
    else
    {
      stream << "Resources: null\n";
    }

    this->LastReport = stream.str();
    ++this->ReportCount;
    return this->LastReport;
  }

  int GetReportCount() const { return this->ReportCount; }
  const std::string& GetLastReport() const { return this->LastReport; }

private:
  int ReportCount;
  std::string LastReport;
};
