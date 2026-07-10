#include "vtkMiniViewer.h"

#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main(int argc, char** argv)
{
  if (argc < 2)
  {
    return Fail("missing viewer test data path");
  }

  vtkMiniViewer viewer;

  if (!viewer.GetRenderWindow() ||
      !viewer.GetRenderer() ||
      !viewer.GetInteractorStyle() ||
      !viewer.GetActor() ||
      !viewer.GetMapper())
  {
    return Fail("viewer should create the core VTK object graph");
  }

  if (viewer.GetRenderer()->GetNumberOfActors() != 1)
  {
    return Fail("viewer should add its actor to the renderer");
  }

  if (viewer.GetRenderer()->GetActor(0) != viewer.GetActor())
  {
    return Fail("renderer should contain the viewer actor");
  }

  if (!viewer.LoadPolyDataFile(argv[1]))
  {
    return Fail("viewer should load a MiniVTK polydata file");
  }

  vtkPolyData* input = viewer.GetMapper()->GetInput();
  if (!input ||
      input->GetNumberOfPoints() != 3 ||
      input->GetNumberOfTriangles() != 1)
  {
    return Fail("viewer mapper should receive reader output");
  }

  if (viewer.GetRenderer()->GetActiveCamera()->GetParallelProjection() != true)
  {
    return Fail("viewer should configure a predictable default camera mode");
  }

  return 0;
}
