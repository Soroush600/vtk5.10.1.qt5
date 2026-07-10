#pragma once

#include "vtkTypes.h"

class vtkCamera
{
public:
  vtkCamera()
    : Position(vtkMakeVec3(0.0, -6.0, 2.0)),
      FocalPoint(vtkMakeVec3(0.0, 0.0, 0.0)),
      ViewUp(vtkMakeVec3(0.0, 0.0, 1.0)),
      ClippingNear(0.1),
      ClippingFar(100.0),
      ViewAngle(35.0),
      ParallelProjection(false),
      ParallelScale(1.0)
  {
  }

  void SetPosition(double x, double y, double z)
  {
    this->Position = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetPosition() const { return this->Position; }

  void SetFocalPoint(double x, double y, double z)
  {
    this->FocalPoint = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetFocalPoint() const { return this->FocalPoint; }

  void SetViewUp(double x, double y, double z)
  {
    this->ViewUp = vtkNormalize(vtkMakeVec3(x, y, z));
  }

  vtkVec3 GetViewUp() const { return this->ViewUp; }

  void SetViewAngle(double degrees)
  {
    if (degrees > 0.0 && degrees < 180.0)
    {
      this->ViewAngle = degrees;
    }
  }

  double GetViewAngle() const { return this->ViewAngle; }

  void SetParallelProjection(bool value)
  {
    this->ParallelProjection = value;
  }

  bool GetParallelProjection() const { return this->ParallelProjection; }

  void SetParallelScale(double scale)
  {
    if (scale > 0.0)
    {
      this->ParallelScale = scale;
    }
  }

  double GetParallelScale() const { return this->ParallelScale; }

  void SetClippingRange(double nearPlane, double farPlane)
  {
    if (nearPlane > 0.0 && farPlane > nearPlane)
    {
      this->ClippingNear = nearPlane;
      this->ClippingFar = farPlane;
    }
  }

  void GetClippingRange(double& nearPlane, double& farPlane) const
  {
    nearPlane = this->ClippingNear;
    farPlane = this->ClippingFar;
  }

  double GetDistance() const
  {
    return vtkLength(vtkSubtract(this->Position, this->FocalPoint));
  }

  void Azimuth(double degrees)
  {
    const vtkVec3 offset = vtkSubtract(this->Position, this->FocalPoint);
    const vtkVec3 rotated = vtkRotateAroundAxis(offset, this->ViewUp, degrees);
    this->Position = vtkAdd(this->FocalPoint, rotated);
  }

  void Elevation(double degrees)
  {
    const vtkVec3 offset = vtkSubtract(this->Position, this->FocalPoint);
    vtkVec3 right = vtkCross(this->ViewUp, vtkNormalize(vtkScale(offset, -1.0)));
    right = vtkNormalize(right);
    const vtkVec3 rotated = vtkRotateAroundAxis(offset, right, degrees);
    this->Position = vtkAdd(this->FocalPoint, rotated);
    this->ViewUp = vtkNormalize(vtkRotateAroundAxis(this->ViewUp, right, degrees));
  }

  void Dolly(double factor)
  {
    if (factor > 0.0)
    {
      const vtkVec3 offset = vtkSubtract(this->Position, this->FocalPoint);
      this->Position = vtkAdd(this->FocalPoint, vtkScale(offset, 1.0 / factor));
    }
  }

private:
  vtkVec3 Position;
  vtkVec3 FocalPoint;
  vtkVec3 ViewUp;
  double ClippingNear;
  double ClippingFar;
  double ViewAngle;
  bool ParallelProjection;
  double ParallelScale;
};
