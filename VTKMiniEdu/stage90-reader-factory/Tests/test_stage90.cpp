#include "vtkReaderFactory.h"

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
  int failed = 0;

  vtkPolyDataAlgorithm* poly = vtkReaderFactory::CreateReader("model.poly");
  failed |= Expect(poly != 0, "factory should create a polydata reader for .poly");
  failed |= Expect(poly && poly->IsA("vtkPolyDataReader"), ".poly should map to vtkPolyDataReader");
  if (poly)
  {
    poly->UnRegister();
  }

  vtkPolyDataAlgorithm* stl = vtkReaderFactory::CreateReader("mesh.STL");
  failed |= Expect(stl != 0, "factory should create an STL reader for .STL");
  failed |= Expect(stl && stl->IsA("vtkSTLReader"), ".STL should map to vtkSTLReader");
  if (stl)
  {
    stl->UnRegister();
  }

  vtkPolyDataAlgorithm* obj = vtkReaderFactory::CreateReader("mesh.obj");
  failed |= Expect(obj != 0, "factory should create an OBJ reader for .obj");
  failed |= Expect(obj && obj->IsA("vtkOBJReader"), ".obj should map to vtkOBJReader");
  if (obj)
  {
    obj->UnRegister();
  }

  vtkPolyDataAlgorithm* unknown = vtkReaderFactory::CreateReader("volume.raw");
  failed |= Expect(unknown == 0, "unknown extension should not create a reader");

  vtkPolyDataAlgorithm* noExtension = vtkReaderFactory::CreateReader("README");
  failed |= Expect(noExtension == 0, "filename without extension should not create a reader");

  return failed;
}
