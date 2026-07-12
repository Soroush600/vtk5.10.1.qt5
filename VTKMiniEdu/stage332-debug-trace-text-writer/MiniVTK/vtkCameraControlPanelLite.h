#pragma once

#include "vtkCamera.h"
#include "vtkTypes.h"

class vtkCameraControlPanelLite
{
public:
  vtkCameraControlPanelLite()
    : Camera(0),
      Position(vtkMakeVec3(0.0, -6.0, 2.0)),
      FocalPoint(vtkMakeVec3(0.0, 0.0, 0.0)),
      ViewUp(vtkMakeVec3(0.0, 0.0, 1.0)),
      ParallelProjection(false),
      ParallelScale(1.0),
      ClippingNear(0.1),
      ClippingFar(100.0)
  {
  }

  void SetCamera(vtkCamera* camera)
  {
    this->Camera = camera;
  }

  vtkCamera* GetCamera() const
  {
    return this->Camera;
  }

  void SetPosition(double x, double y, double z)
  {
    this->Position = vtkMakeVec3(x, y, z);
  }

  void SetFocalPoint(double x, double y, double z)
  {
    this->FocalPoint = vtkMakeVec3(x, y, z);
  }

  void SetViewUp(double x, double y, double z)
  {
    this->ViewUp = vtkMakeVec3(x, y, z);
  }

  void SetParallelProjection(bool value)
  {
    this->ParallelProjection = value;
  }

  void SetParallelScale(double value)
  {
    this->ParallelScale = value;
  }

  void SetClippingRange(double nearPlane, double farPlane)
  {
    this->ClippingNear = nearPlane;
    this->ClippingFar = farPlane;
  }

  bool Apply()
  {
    if (!this->Camera)
    {
      return false;
    }

    this->Camera->SetPosition(this->Position.x, this->Position.y, this->Position.z);
    this->Camera->SetFocalPoint(this->FocalPoint.x, this->FocalPoint.y, this->FocalPoint.z);
    this->Camera->SetViewUp(this->ViewUp.x, this->ViewUp.y, this->ViewUp.z);
    this->Camera->SetParallelProjection(this->ParallelProjection);
    this->Camera->SetParallelScale(this->ParallelScale);
    this->Camera->SetClippingRange(this->ClippingNear, this->ClippingFar);
    return true;
  }

private:
  vtkCamera* Camera;
  vtkVec3 Position;
  vtkVec3 FocalPoint;
  vtkVec3 ViewUp;
  bool ParallelProjection;
  double ParallelScale;
  double ClippingNear;
  double ClippingFar;
};
