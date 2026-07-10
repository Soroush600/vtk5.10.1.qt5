#pragma once

#include "vtkObject.h"

class vtkInteractorStyleTrackballCamera;
class vtkRenderer;

class vtkRenderWindow : public vtkObject
{
public:
  static vtkRenderWindow* New();

  virtual bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkRenderWindow") ||
      this->vtkObject::IsA(typeName);
  }

  virtual void AddRenderer(vtkRenderer* renderer) = 0;
  virtual int GetNumberOfRenderers() const = 0;
  virtual vtkRenderer* GetRenderer(int index) const = 0;
  virtual void SetSizeForTesting(int width, int height) = 0;
  virtual void SetInteractorStyle(vtkInteractorStyleTrackballCamera* style) = 0;
  virtual bool Create(int width, int height, const char* title) = 0;
  virtual int Start() = 0;
  virtual void Render() = 0;

protected:
  vtkRenderWindow() {}
  virtual ~vtkRenderWindow() {}
};
