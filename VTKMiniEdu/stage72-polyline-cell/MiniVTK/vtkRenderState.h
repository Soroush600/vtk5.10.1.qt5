#pragma once

class vtkCamera;
class vtkRenderer;

class vtkRenderState
{
public:
  vtkRenderState()
    : Renderer(0),
      Camera(0),
      WindowWidth(1),
      WindowHeight(1),
      FrameId(0),
      UseDepthBuffer(true),
      UseDepthTest(true),
      UseDepthPeeling(false)
  {
  }

  void SetRenderer(vtkRenderer* renderer) { this->Renderer = renderer; }
  vtkRenderer* GetRenderer() const { return this->Renderer; }

  void SetCamera(vtkCamera* camera) { this->Camera = camera; }
  vtkCamera* GetCamera() const { return this->Camera; }

  void SetWindowSize(int width, int height)
  {
    this->WindowWidth = width > 0 ? width : 1;
    this->WindowHeight = height > 0 ? height : 1;
  }

  int GetWindowWidth() const { return this->WindowWidth; }
  int GetWindowHeight() const { return this->WindowHeight; }

  double GetAspectRatio() const
  {
    return static_cast<double>(this->WindowWidth) /
      static_cast<double>(this->WindowHeight);
  }

  void SetFrameId(unsigned long frameId) { this->FrameId = frameId; }
  unsigned long GetFrameId() const { return this->FrameId; }

  void SetUseDepthBuffer(bool value) { this->UseDepthBuffer = value; }
  bool GetUseDepthBuffer() const { return this->UseDepthBuffer; }

  void SetUseDepthTest(bool value) { this->UseDepthTest = value; }
  bool GetUseDepthTest() const { return this->UseDepthTest; }

  void SetUseDepthPeeling(bool value) { this->UseDepthPeeling = value; }
  bool GetUseDepthPeeling() const { return this->UseDepthPeeling; }

private:
  vtkRenderer* Renderer;
  vtkCamera* Camera;
  int WindowWidth;
  int WindowHeight;
  unsigned long FrameId;
  bool UseDepthBuffer;
  bool UseDepthTest;
  bool UseDepthPeeling;
};
