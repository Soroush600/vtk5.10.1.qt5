#include "vtkMiniApplication.h"
#include "vtkMiniVTKOverview.h"
#include "vtkPipelineGraphDumper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

#include <iostream>
#include <string>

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
  failed |= Expect(overview.GetStageNumber() == 100, "overview should identify stage 100");
  failed |= Expect(overview.GetTopicCount() == 4, "overview should expose four major learning topics");
  failed |= Expect(overview.GetTopicName(0) == std::string("rendering"), "first topic should summarize rendering");
  failed |= Expect(overview.GetTopicName(1) == std::string("data-model"), "second topic should summarize data model");
  failed |= Expect(overview.GetTopicName(2) == std::string("pipeline"), "third topic should summarize pipeline");
  failed |= Expect(overview.GetTopicName(3) == std::string("debug-application"), "fourth topic should summarize debug/application");

  const std::string summary = overview.BuildSummary();
  failed |= Expect(Contains(summary, "render window -> renderer -> prop -> mapper -> OpenGL"), "summary should include render flow");
  failed |= Expect(Contains(summary, "polydata -> points/cells -> data arrays"), "summary should include data model flow");
  failed |= Expect(Contains(summary, "algorithm -> executive -> request -> output port"), "summary should include pipeline flow");
  failed |= Expect(Contains(summary, "logger -> timer -> graph dump -> scene/application"), "summary should include debug and application flow");

  vtkSphereSource source;
  vtkPolyDataNormals normals;
  source.SetDebugName("overview.source");
  normals.SetDebugName("overview.normals");
  normals.SetInputConnection(source.GetOutputPort());
  const std::string graph = vtkPipelineGraphDumper::Dump(&normals);
  failed |= Expect(Contains(graph, "name=overview.normals"), "stage100 should retain graph dump debug names");
  failed |= Expect(Contains(graph, "edge node1:0 -> node0:0"), "stage100 should retain pipeline graph edges");

  const char* argv[] = {
    "stage100_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage100 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage100 should retain debug flag");
  failed |= Expect(app.GetInputFileName() == "viewer.poly", "stage100 should retain input file configuration");

  return failed;
}
