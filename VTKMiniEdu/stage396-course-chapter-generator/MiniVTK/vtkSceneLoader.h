#ifndef MINI_VTK_SCENE_LOADER_H
#define MINI_VTK_SCENE_LOADER_H

#include "vtkOBJReader.h"
#include "vtkPolyDataAlgorithm.h"
#include "vtkPolyDataMapper.h"
#include "vtkPolyDataReader.h"
#include "vtkReaderFactory.h"
#include "vtkRenderer.h"
#include "vtkSTLReader.h"

class vtkSceneLoader
{
public:
  vtkSceneLoader()
    : Reader(0)
  {
  }

  ~vtkSceneLoader()
  {
    this->ClearReader();
  }

  vtkPolyDataAlgorithm* GetReader() const
  {
    return this->Reader;
  }

  bool Load(const char* fileName, vtkPolyDataMapper* mapper, vtkRenderer* renderer)
  {
    this->ClearReader();
    if (!mapper)
    {
      return false;
    }

    vtkPolyDataAlgorithm* reader = vtkReaderFactory::CreateReader(fileName);
    if (!reader)
    {
      mapper->SetInputConnection(0);
      mapper->SetInputData(0);
      return false;
    }

    this->Reader = reader;
    this->SetReaderFileName(this->Reader, fileName);
    mapper->SetInputConnection(this->Reader->GetOutputPort());
    mapper->Update();

    if (renderer)
    {
      renderer->ResetCamera();
    }

    vtkPolyData* input = mapper->GetInput();
    return input && input->GetNumberOfPoints() > 0;
  }

private:
  vtkSceneLoader(const vtkSceneLoader&);
  void operator=(const vtkSceneLoader&);

  void ClearReader()
  {
    if (this->Reader)
    {
      this->Reader->UnRegister();
      this->Reader = 0;
    }
  }

  void SetReaderFileName(vtkPolyDataAlgorithm* reader, const char* fileName)
  {
    if (!reader)
    {
      return;
    }
    if (reader->IsA("vtkPolyDataReader"))
    {
      static_cast<vtkPolyDataReader*>(reader)->SetFileName(fileName);
    }
    else if (reader->IsA("vtkSTLReader"))
    {
      static_cast<vtkSTLReader*>(reader)->SetFileName(fileName);
    }
    else if (reader->IsA("vtkOBJReader"))
    {
      static_cast<vtkOBJReader*>(reader)->SetFileName(fileName);
    }
  }

  vtkPolyDataAlgorithm* Reader;
};

#endif
