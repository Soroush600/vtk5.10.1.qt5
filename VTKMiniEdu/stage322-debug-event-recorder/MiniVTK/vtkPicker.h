#pragma once

#include "vtkActor.h"
#include "vtkRenderer.h"

class vtkPicker
{
public:
  vtkPicker() : PickedActor(0) {}

  int PickRay(vtkVec3 origin, vtkVec3 direction, vtkRenderer* renderer)
  {
    this->PickedActor = 0;
    if (!renderer)
    {
      return 0;
    }

    const vtkVec3 rayDirection = vtkNormalize(direction);
    double bestT = 0.0;
    bool hasHit = false;

    for (int i = 0; i < renderer->GetNumberOfActors(); ++i)
    {
      vtkActor* actor = renderer->GetActor(i);
      if (!actor || !actor->GetVisibility() || !actor->GetPickable() || !actor->GetMapper())
      {
        continue;
      }

      actor->GetMapper()->Update();
      vtkPolyData* data = actor->GetMapper()->GetInput();
      if (!data || data->GetNumberOfPoints() == 0)
      {
        continue;
      }

      vtkVec3 center = vtkMakeVec3(0.0, 0.0, 0.0);
      for (int p = 0; p < data->GetNumberOfPoints(); ++p)
      {
        center = vtkAdd(center, actor->GetTransform()->TransformPoint(data->GetPoint(p)));
      }
      center = vtkScale(center, 1.0 / static_cast<double>(data->GetNumberOfPoints()));

      double radius = 0.0;
      for (int p = 0; p < data->GetNumberOfPoints(); ++p)
      {
        const vtkVec3 worldPoint = actor->GetTransform()->TransformPoint(data->GetPoint(p));
        const double distance = vtkLength(vtkSubtract(worldPoint, center));
        if (distance > radius)
        {
          radius = distance;
        }
      }

      double t = 0.0;
      if (this->IntersectSphere(origin, rayDirection, center, radius, &t))
      {
        if (!hasHit || t < bestT)
        {
          hasHit = true;
          bestT = t;
          this->PickedActor = actor;
        }
      }
    }

    return this->PickedActor ? 1 : 0;
  }

  vtkActor* GetActor() const
  {
    return this->PickedActor;
  }

private:
  bool IntersectSphere(vtkVec3 origin, vtkVec3 direction, vtkVec3 center, double radius, double* tOut) const
  {
    const vtkVec3 oc = vtkSubtract(origin, center);
    const double b = 2.0 * vtkDot(oc, direction);
    const double c = vtkDot(oc, oc) - radius * radius;
    const double discriminant = b * b - 4.0 * c;
    if (discriminant < 0.0)
    {
      return false;
    }

    const double root = std::sqrt(discriminant);
    const double t0 = (-b - root) * 0.5;
    const double t1 = (-b + root) * 0.5;
    if (t0 >= 0.0)
    {
      *tOut = t0;
      return true;
    }
    if (t1 >= 0.0)
    {
      *tOut = t1;
      return true;
    }
    return false;
  }

  vtkActor* PickedActor;
};
