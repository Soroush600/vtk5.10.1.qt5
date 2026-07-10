#include "vtkOpenGLPolyDataMapper.h"
#include "vtkRenderer.h"
#include "vtkSceneLoader.h"

#include <fstream>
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

static void WritePolyFile(const char* fileName)
{
  std::ofstream output(fileName);
  output << "POINTS 3\n";
  output << "0 0 0\n";
  output << "1 0 0\n";
  output << "0 1 0\n";
  output << "TRIANGLES 1\n";
  output << "0 1 2\n";
}

int main()
{
  const char* fileName = "stage91_scene.poly";
  WritePolyFile(fileName);

  vtkSceneLoader loader;
  vtkOpenGLPolyDataMapper mapper;
  vtkRenderer renderer;

  int failed = 0;
  failed |= Expect(loader.GetReader() == 0, "loader should start without reader");

  const bool loaded = loader.Load(fileName, &mapper, &renderer);
  failed |= Expect(loaded, "loader should load supported polydata file");
  failed |= Expect(loader.GetReader() != 0, "loader should keep created reader alive");
  failed |= Expect(loader.GetReader() && loader.GetReader()->IsA("vtkPolyDataReader"), "loader should use vtkPolyDataReader for .poly");
  failed |= Expect(mapper.GetInput() != 0, "loader should update mapper input");
  failed |= Expect(mapper.GetInput() && mapper.GetInput()->GetNumberOfPoints() == 3, "mapper input should contain loaded points");
  failed |= Expect(mapper.GetInput() && mapper.GetInput()->GetNumberOfTriangles() == 1, "mapper input should contain loaded triangle");

  const bool unknown = loader.Load("stage91_scene.unknown", &mapper, &renderer);
  failed |= Expect(!unknown, "loader should reject unknown file extension");
  failed |= Expect(loader.GetReader() == 0, "failed load should clear current reader");

  return failed;
}
