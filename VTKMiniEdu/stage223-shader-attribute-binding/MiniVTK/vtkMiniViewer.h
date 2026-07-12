#ifndef MINI_VTK_MINI_VIEWER_H
#define MINI_VTK_MINI_VIEWER_H

#include "vtkActor.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyDataReader.h"
#include "vtkRenderer.h"
#include "vtkRenderWindow.h"
#include "vtkSceneLoader.h"
#include "vtkWin32OpenGLRenderWindow.h"

class vtkMiniViewer
{
public:
  vtkMiniViewer()
    : Window(vtkRenderWindow::New())
  {
    this->Actor.SetMapper(&this->Mapper);
    this->Renderer.SetLayer(0);
    this->Renderer.SetViewport(0.0, 0.0, 1.0, 1.0);
    this->OverlayRenderer.SetLayer(1);
    this->OverlayRenderer.SetViewport(0.75, 0.75, 1.0, 1.0);
    this->Renderer.AddActor(&this->Actor);
    this->Renderer.GetActiveCamera()->SetParallelProjection(true);
    this->OverlayRenderer.GetActiveCamera()->SetParallelProjection(true);
    this->Style.SetRenderer(&this->Renderer);
    if (this->Window)
    {
      this->Window->AddRenderer(&this->Renderer);
      this->Window->AddRenderer(&this->OverlayRenderer);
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
  vtkRenderer* GetOverlayRenderer() { return &this->OverlayRenderer; }
  vtkInteractorStyleTrackballCamera* GetInteractorStyle() { return &this->Style; }
  vtkActor* GetActor() { return &this->Actor; }
  vtkOpenGLPolyDataMapper* GetMapper() { return &this->Mapper; }
  vtkPolyDataReader* GetPolyDataReader() { return &this->PolyDataReader; }
  vtkSceneLoader* GetSceneLoader() { return &this->SceneLoader; }

  bool LoadDataFile(const char* fileName)
  {
    return this->SceneLoader.Load(fileName, &this->Mapper, &this->Renderer);
  }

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
  vtkSceneLoader SceneLoader;
  vtkOpenGLPolyDataMapper Mapper;
  vtkActor Actor;
  vtkRenderer Renderer;
  vtkRenderer OverlayRenderer;
  vtkInteractorStyleTrackballCamera Style;
  vtkRenderWindow* Window;
};

#endif
