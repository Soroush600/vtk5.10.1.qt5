#include "vtkPolyDataMapper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

#include <cstdlib>
#include <iostream>

namespace
{
void expect(bool value, const char* message)
{
  if (!value)
  {
    std::cerr << message << std::endl;
    std::exit(1);
  }
}
}

int main()
{
  vtkSphereSource sphere;
  sphere.SetThetaResolution(8);
  sphere.SetPhiResolution(4);

  vtkPolyDataNormals normals;
  normals.SetInputConnection(sphere.GetOutputPort());

  vtkPolyDataMapper mapper;
  mapper.SetInputConnection(normals.GetOutputPort());

  expect(sphere.GetMTime() > 0, "source should have modified time");
  expect(normals.GetMTime() > 0, "filter should have modified time");

  mapper.Update();
  expect(sphere.GetExecuteCount() == 1, "first update should execute source");
  expect(normals.GetExecuteCount() == 1, "first update should execute filter");

  mapper.Update();
  expect(sphere.GetExecuteCount() == 1, "second update without changes should not execute source");
  expect(normals.GetExecuteCount() == 1, "second update without changes should not execute filter");

  const unsigned long oldMTime = sphere.GetMTime();
  sphere.SetRadius(2.0);
  expect(sphere.GetMTime() > oldMTime, "changing source parameter should modify source");

  mapper.Update();
  expect(sphere.GetExecuteCount() == 2, "changed source should execute again");
  expect(normals.GetExecuteCount() == 2, "filter should execute when upstream output changed");

  vtkPolyData* mappedData = mapper.GetInput();
  expect(mappedData != 0, "mapper should still have input after cached update");
  expect(mappedData->GetNumberOfPointNormals() == mappedData->GetNumberOfPoints(),
    "updated pipeline should still produce normals");

  return 0;
}
