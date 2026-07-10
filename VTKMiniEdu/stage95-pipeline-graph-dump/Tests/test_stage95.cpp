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
  vtkSphereSource sourceA;
  vtkSphereSource sourceB;
  vtkPolyDataNormals normals;

  normals.SetInputConnection(0, sourceA.GetOutputPort());
  normals.AddInputConnection(1, sourceB.GetOutputPort());

  const std::string graph = vtkPipelineGraphDumper::Dump(&normals);

  int failed = 0;
  failed |= Expect(Contains(graph, "nodes=3"), "graph dump should include node count");
  failed |= Expect(Contains(graph, "node0 outputs=1 inputs=2"), "sink node should report output and input ports");
  failed |= Expect(Contains(graph, "node1 outputs=1 inputs=0"), "first source node should report no inputs");
  failed |= Expect(Contains(graph, "node2 outputs=1 inputs=0"), "second source node should report no inputs");
  failed |= Expect(Contains(graph, "edge node1:0 -> node0:0"), "graph dump should include first input edge");
  failed |= Expect(Contains(graph, "edge node2:0 -> node0:1"), "graph dump should include second input edge");

  const std::string empty = vtkPipelineGraphDumper::Dump(0);
  failed |= Expect(empty == "nodes=0\n", "null root should dump an empty graph");

  return failed;
}
