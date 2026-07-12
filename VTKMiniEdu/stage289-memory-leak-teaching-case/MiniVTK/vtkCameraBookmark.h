#ifndef MINI_VTK_CAMERA_BOOKMARK_H
#define MINI_VTK_CAMERA_BOOKMARK_H

#include "vtkCamera.h"
#include "vtkTypes.h"

class vtkCameraBookmark
{
public:
  vtkCameraBookmark()
    : Position(vtkMakeVec3(0.0, -6.0, 2.0)),
      FocalPoint(vtkMakeVec3(0.0, 0.0, 0.0)),
      ViewUp(vtkMakeVec3(0.0, 0.0, 1.0)),
      ViewAngle(35.0),
      ParallelProjection(false),
      ParallelScale(1.0),
      ClippingNear(0.1),
      ClippingFar(100.0)
  {
  }

  void SaveFrom(const vtkCamera* camera)
  {
    if (!camera)
    {
      return;
    }

    this->Position = camera->GetPosition();
    this->FocalPoint = camera->GetFocalPoint();
    this->ViewUp = camera->GetViewUp();
    this->ViewAngle = camera->GetViewAngle();
    this->ParallelProjection = camera->GetParallelProjection();
    this->ParallelScale = camera->GetParallelScale();
    camera->GetClippingRange(this->ClippingNear, this->ClippingFar);
  }

  void RestoreTo(vtkCamera* camera) const
  {
    if (!camera)
    {
      return;
    }

    camera->SetPosition(this->Position.x, this->Position.y, this->Position.z);
    camera->SetFocalPoint(this->FocalPoint.x, this->FocalPoint.y, this->FocalPoint.z);
    camera->SetViewUp(this->ViewUp.x, this->ViewUp.y, this->ViewUp.z);
    camera->SetViewAngle(this->ViewAngle);
    camera->SetParallelProjection(this->ParallelProjection);
    camera->SetParallelScale(this->ParallelScale);
    camera->SetClippingRange(this->ClippingNear, this->ClippingFar);
  }

  vtkVec3 GetPosition() const { return this->Position; }
  vtkVec3 GetFocalPoint() const { return this->FocalPoint; }
  vtkVec3 GetViewUp() const { return this->ViewUp; }
  double GetViewAngle() const { return this->ViewAngle; }
  bool GetParallelProjection() const { return this->ParallelProjection; }
  double GetParallelScale() const { return this->ParallelScale; }

  void GetClippingRange(double& nearPlane, double& farPlane) const
  {
    nearPlane = this->ClippingNear;
    farPlane = this->ClippingFar;
  }

private:
  vtkVec3 Position;
  vtkVec3 FocalPoint;
  vtkVec3 ViewUp;
  double ViewAngle;
  bool ParallelProjection;
  double ParallelScale;
  double ClippingNear;
  double ClippingFar;
};

#endif
