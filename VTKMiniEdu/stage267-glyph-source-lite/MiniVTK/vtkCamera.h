#pragma once

#include "vtkMatrix4x4.h"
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

  vtkMatrix4x4 GetViewMatrix() const
  {
    const vtkVec3 forward = vtkNormalize(vtkSubtract(this->FocalPoint, this->Position));
    const vtkVec3 side = vtkNormalize(vtkCross(forward, this->ViewUp));
    const vtkVec3 up = vtkCross(side, forward);

    vtkMatrix4x4 matrix;
    matrix.Identity();
    matrix.SetElement(0, 0, side.x);
    matrix.SetElement(0, 1, side.y);
    matrix.SetElement(0, 2, side.z);
    matrix.SetElement(0, 3, -vtkDot(side, this->Position));

    matrix.SetElement(1, 0, up.x);
    matrix.SetElement(1, 1, up.y);
    matrix.SetElement(1, 2, up.z);
    matrix.SetElement(1, 3, -vtkDot(up, this->Position));

    matrix.SetElement(2, 0, -forward.x);
    matrix.SetElement(2, 1, -forward.y);
    matrix.SetElement(2, 2, -forward.z);
    matrix.SetElement(2, 3, vtkDot(forward, this->Position));
    return matrix;
  }

  vtkMatrix4x4 GetProjectionMatrix(double aspect) const
  {
    vtkMatrix4x4 matrix;
    matrix.Identity();
    if (aspect <= 0.0)
    {
      aspect = 1.0;
    }

    if (this->ParallelProjection)
    {
      const double top = this->ParallelScale;
      const double right = top * aspect;
      matrix.SetElement(0, 0, 1.0 / right);
      matrix.SetElement(1, 1, 1.0 / top);
      matrix.SetElement(2, 2, -2.0 / (this->ClippingFar - this->ClippingNear));
      matrix.SetElement(2, 3, -(this->ClippingFar + this->ClippingNear) /
        (this->ClippingFar - this->ClippingNear));
      return matrix;
    }

    const double radians = this->ViewAngle * 3.14159265358979323846 / 180.0;
    const double f = 1.0 / std::tan(radians * 0.5);
    matrix.SetElement(0, 0, f / aspect);
    matrix.SetElement(1, 1, f);
    matrix.SetElement(2, 2, -(this->ClippingFar + this->ClippingNear) /
      (this->ClippingFar - this->ClippingNear));
    matrix.SetElement(2, 3, -(2.0 * this->ClippingFar * this->ClippingNear) /
      (this->ClippingFar - this->ClippingNear));
    matrix.SetElement(3, 2, -1.0);
    matrix.SetElement(3, 3, 0.0);
    return matrix;
  }

  vtkMatrix4x4 GetCompositeProjectionMatrix(double aspect) const
  {
    return vtkMatrix4x4::Multiply(this->GetProjectionMatrix(aspect), this->GetViewMatrix());
  }

  void ComputePickRay(int displayX, int displayY, int width, int height,
    vtkVec3& origin, vtkVec3& direction) const
  {
    if (width <= 0)
    {
      width = 1;
    }
    if (height <= 0)
    {
      height = 1;
    }

    const double aspect = static_cast<double>(width) / static_cast<double>(height);
    const vtkVec3 forward = vtkNormalize(vtkSubtract(this->FocalPoint, this->Position));
    vtkVec3 right = vtkNormalize(vtkCross(forward, this->ViewUp));
    vtkVec3 up = vtkNormalize(vtkCross(right, forward));

    const double ndcX = (static_cast<double>(displayX) / static_cast<double>(width)) * 2.0 - 1.0;
    const double ndcY = (static_cast<double>(displayY) / static_cast<double>(height)) * 2.0 - 1.0;

    if (this->ParallelProjection)
    {
      const double halfHeight = this->ParallelScale;
      const double halfWidth = halfHeight * aspect;
      origin = vtkAdd(this->Position,
        vtkAdd(vtkScale(right, ndcX * halfWidth), vtkScale(up, ndcY * halfHeight)));
      direction = forward;
      return;
    }

    const double radians = this->ViewAngle * 3.14159265358979323846 / 180.0;
    const double halfHeight = std::tan(radians * 0.5);
    const double halfWidth = halfHeight * aspect;
    const vtkVec3 imagePoint = vtkAdd(forward,
      vtkAdd(vtkScale(right, ndcX * halfWidth), vtkScale(up, ndcY * halfHeight)));
    origin = this->Position;
    direction = vtkNormalize(imagePoint);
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
