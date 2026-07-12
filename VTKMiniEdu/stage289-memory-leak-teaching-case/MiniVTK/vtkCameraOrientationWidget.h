#pragma once

#include "vtkAxesActor.h"
#include "vtkCamera.h"
#include "vtkTypes.h"

class vtkCameraOrientationWidget
{
public:
  vtkCameraOrientationWidget()
    : Camera(0),
      AxesActor(0),
      Forward(vtkMakeVec3(0.0, 1.0, 0.0)),
      Up(vtkMakeVec3(0.0, 0.0, 1.0)),
      Right(vtkMakeVec3(1.0, 0.0, 0.0))
  {
  }

  void SetCamera(vtkCamera* camera)
  {
    this->Camera = camera;
  }

  vtkCamera* GetCamera() const { return this->Camera; }

  void SetAxesActor(vtkAxesActor* axesActor)
  {
    this->AxesActor = axesActor;
  }

  vtkAxesActor* GetAxesActor() const { return this->AxesActor; }

  bool UpdateFromCamera()
  {
    if (!this->Camera)
    {
      return false;
    }

    this->Forward = vtkNormalize(
      vtkSubtract(this->Camera->GetFocalPoint(), this->Camera->GetPosition()));
    this->Up = vtkNormalize(this->Camera->GetViewUp());
    this->Right = vtkNormalize(vtkCross(this->Forward, this->Up));
    this->Up = vtkNormalize(vtkCross(this->Right, this->Forward));
    return true;
  }

  vtkVec3 GetForwardDirection() const { return this->Forward; }
  vtkVec3 GetUpDirection() const { return this->Up; }
  vtkVec3 GetRightDirection() const { return this->Right; }

private:
  vtkCamera* Camera;
  vtkAxesActor* AxesActor;
  vtkVec3 Forward;
  vtkVec3 Up;
  vtkVec3 Right;
};
