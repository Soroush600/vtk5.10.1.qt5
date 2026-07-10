#ifndef MINI_VTK_MINI_VIEWER_H
#define MINI_VTK_MINI_VIEWER_H

#include "vtkActor.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyDataReader.h"
#include "vtkRenderer.h"
#include "vtkRenderWindow.h"
#include "vtkWin32OpenGLRenderWindow.h"

class vtkMiniViewer
{
public:
  vtkMiniViewer()
    : Window(vtkRenderWindow::New())
  {
    this->Actor.SetMapper(&this->Mapper);
    this->Renderer.AddActor(&this->Actor);
    this->Renderer.GetActiveCamera()->SetParallelProjection(true);
    this->Style.SetRenderer(&this->Renderer);
    if (this->Window)
    {
      this->Window->AddRenderer(&this->Renderer);
      this->Window->SetInteractorStyle(&this->Style);
    }
  }

  ~vtkMiniViewer()
  {
    if (this->Window)
    {
      this->Window->Delete();
      this->Window = 0;
    }
  }

  vtkRenderWindow* GetRenderWindow() { return this->Window; }
  vtkRenderer* GetRenderer() { return &this->Renderer; }
  vtkInteractorStyleTrackballCamera* GetInteractorStyle() { return &this->Style; }
  vtkActor* GetActor() { return &this->Actor; }
  vtkOpenGLPolyDataMapper* GetMapper() { return &this->Mapper; }
  vtkPolyDataReader* GetPolyDataReader() { return &this->PolyDataReader; }

  bool LoadPolyDataFile(const char* fileName)
  {
    this->PolyDataReader.SetFileName(fileName);
    this->PolyDataReader.Update();
    this->Mapper.SetInputConnection(this->PolyDataReader.GetOutputPort());
    this->Mapper.Update();
    this->Renderer.ResetCamera();
    return this->Mapper.GetInput() && this->Mapper.GetInput()->GetNumberOfPoints() > 0;
  }

  bool Create(int width, int height, const char* title)
  {
    return this->Window ? this->Window->Create(width, height, title) : false;
  }

  void Render()
  {
    if (this->Window)
    {
      this->Window->Render();
    }
  }

  int Start()
  {
    return this->Window ? this->Window->Start() : 1;
  }

private:
  vtkMiniViewer(const vtkMiniViewer&);
  void operator=(const vtkMiniViewer&);

  vtkPolyDataReader PolyDataReader;
  vtkOpenGLPolyDataMapper Mapper;
  vtkActor Actor;
  vtkRenderer Renderer;
  vtkInteractorStyleTrackballCamera Style;
  vtkRenderWindow* Window;
};

#endif
