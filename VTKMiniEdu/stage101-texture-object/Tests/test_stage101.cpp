#include "vtkMiniApplication.h"
#include "vtkMiniVTKOverview.h"
#include "vtkPipelineGraphDumper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"
#include "vtkTextureObject.h"

#include <iostream>
#include <string>
#include <vector>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

static bool Contains(const std::string& text, const char* pattern)
{
  return text.find(pattern) != std::string::npos;
}

int main()
{
  int failed = 0;

  vtkMiniVTKOverview overview;
  failed |= Expect(overview.GetStageNumber() == 100, "stage101 should retain stage100 overview identity");
  failed |= Expect(overview.GetTopicCount() == 4, "stage101 should retain four major learning topics");

  vtkSphereSource source;
  vtkPolyDataNormals normals;
  source.SetDebugName("stage101.source");
  normals.SetDebugName("stage101.normals");
  normals.SetInputConnection(source.GetOutputPort());
  const std::string graph = vtkPipelineGraphDumper::Dump(&normals);
  failed |= Expect(Contains(graph, "name=stage101.normals"), "stage101 should retain graph dump debug names");
  failed |= Expect(Contains(graph, "edge node1:0 -> node0:0"), "stage101 should retain pipeline graph edges");

  vtkTextureObject* texture = vtkTextureObject::New();
  failed |= Expect(!texture->IsCreated(), "new texture should not own an OpenGL id");
  failed |= Expect(texture->GetHandle() == 0u, "new texture handle should be zero");
  failed |= Expect(texture->GetWidth() == 0, "new texture width should be zero");
  failed |= Expect(texture->GetHeight() == 0, "new texture height should be zero");
  failed |= Expect(texture->GetComponents() == 0, "new texture component count should be zero");

  const unsigned char pixels[] = {
    255, 0, 0, 255,
    0, 255, 0, 255,
    0, 0, 255, 255,
    255, 255, 255, 255
  };
  failed |= Expect(texture->Create2DFromRGBA(2, 2, pixels), "valid RGBA data should create a texture object");
  failed |= Expect(texture->IsCreated(), "created texture should report ownership");
  failed |= Expect(texture->GetHandle() != 0u, "created texture should expose a non-zero teaching handle");
  failed |= Expect(texture->GetTarget() == vtkTextureObject::Texture2D, "created texture should remember 2D target");
  failed |= Expect(texture->GetWidth() == 2, "created texture should remember width");
  failed |= Expect(texture->GetHeight() == 2, "created texture should remember height");
  failed |= Expect(texture->GetComponents() == 4, "created RGBA texture should remember component count");
  failed |= Expect(texture->GetUploadMTime() > 0, "upload should advance texture upload time");

  const std::vector<unsigned char>& uploaded = texture->GetUploadedPixelsForDebug();
  failed |= Expect(uploaded.size() == 16, "debug pixel copy should contain uploaded RGBA bytes");
  failed |= Expect(uploaded[0] == 255 && uploaded[1] == 0 && uploaded[2] == 0 && uploaded[3] == 255,
                   "debug pixel copy should retain first texel");

  texture->ReleaseGraphicsResources();
  failed |= Expect(!texture->IsCreated(), "released texture should no longer own a handle");
  failed |= Expect(texture->GetHandle() == 0u, "released texture handle should be zero");
  failed |= Expect(texture->GetWidth() == 0, "released texture width should be reset");
  failed |= Expect(texture->GetHeight() == 0, "released texture height should be reset");
  failed |= Expect(texture->GetUploadedPixelsForDebug().empty(), "released texture should clear debug pixels");
  texture->UnRegister();

  vtkTextureObject* invalid = vtkTextureObject::New();
  failed |= Expect(!invalid->Create2DFromRGBA(0, 2, pixels), "zero width texture should be rejected");
  failed |= Expect(!invalid->Create2DFromRGBA(2, 0, pixels), "zero height texture should be rejected");
  failed |= Expect(!invalid->Create2DFromRGBA(2, 2, 0), "null pixel data should be rejected");
  failed |= Expect(!invalid->IsCreated(), "invalid uploads should not create a texture");
  invalid->UnRegister();

  const char* argv[] = {
    "stage101_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage101 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage101 should retain debug flag");
  failed |= Expect(app.GetInputFileName() == "viewer.poly", "stage101 should retain input file configuration");

  return failed;
}
