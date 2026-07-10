#include "vtkObject.h"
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

  vtkObject* object = vtkObject::New();
  failed |= Expect(object->GetDebugName() == std::string(""), "object should start without debug name");
  object->SetDebugName("temporary-object");
  failed |= Expect(object->GetDebugName() == std::string("temporary-object"), "object should store debug name");
  object->SetDebugName(0);
  failed |= Expect(object->GetDebugName() == std::string(""), "null debug name should clear name");
  object->Delete();

  vtkSphereSource source;
  vtkPolyDataNormals normals;
  source.SetDebugName("source.sphere");
  normals.SetDebugName("filter.normals");
  normals.SetInputConnection(source.GetOutputPort());

  const std::string graph = vtkPipelineGraphDumper::Dump(&normals);
  failed |= Expect(Contains(graph, "node0 name=filter.normals outputs=1 inputs=1"), "graph dump should include root debug name");
  failed |= Expect(Contains(graph, "node1 name=source.sphere outputs=1 inputs=0"), "graph dump should include producer debug name");
  failed |= Expect(Contains(graph, "edge node1:0 -> node0:0"), "graph dump should keep edge format stable");

  return failed;
}
