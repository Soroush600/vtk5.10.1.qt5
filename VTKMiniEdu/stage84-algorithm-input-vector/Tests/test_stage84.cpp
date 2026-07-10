#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

#include <iostream>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  vtkSphereSource sourceA;
  vtkSphereSource sourceB;
  vtkPolyDataNormals normals;

  int failed = 0;
  failed |= Expect(normals.GetNumberOfInputPorts() == 0, "algorithm should start with no input ports");

  normals.SetInputConnection(0, sourceA.GetOutputPort());
  failed |= Expect(normals.GetNumberOfInputPorts() == 1, "setting port 0 should create one input port");
  failed |= Expect(normals.GetNumberOfInputConnections(0) == 1, "port 0 should contain one connection");
  failed |= Expect(normals.GetInputConnection(0, 0) == sourceA.GetOutputPort(), "port 0 connection should be retrievable");
  failed |= Expect(normals.GetInputConnection(0, 1) == 0, "missing connection index should return null");

  normals.AddInputConnection(0, sourceB.GetOutputPort());
  failed |= Expect(normals.GetNumberOfInputConnections(0) == 2, "AddInputConnection should append to the port vector");
  failed |= Expect(normals.GetInputConnection(0, 1) == sourceB.GetOutputPort(), "second input connection should be retrievable");

  normals.SetInputConnection(sourceB.GetOutputPort());
  failed |= Expect(normals.GetNumberOfInputConnections(0) == 1, "legacy SetInputConnection should replace port 0");
  failed |= Expect(normals.GetInputConnection(0, 0) == sourceB.GetOutputPort(), "legacy SetInputConnection should use port 0");

  normals.SetInputConnection(2, sourceA.GetOutputPort());
  failed |= Expect(normals.GetNumberOfInputPorts() == 3, "setting sparse port should grow input port vector");
  failed |= Expect(normals.GetNumberOfInputConnections(1) == 0, "unset middle port should have zero connections");
  failed |= Expect(normals.GetInputConnection(2, 0) == sourceA.GetOutputPort(), "sparse port connection should be retrievable");

  return failed;
}
