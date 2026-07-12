#ifndef MINI_VTK_SCENE_DESCRIPTION_H
#define MINI_VTK_SCENE_DESCRIPTION_H

#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkTypes.h"

#include <fstream>
#include <string>

class vtkSceneDescription
{
public:
  vtkSceneDescription()
    : DataFileName(),
      ActorColor(vtkMakeVec3(0.85, 0.85, 0.85)),
      ActorTranslation(vtkMakeVec3(0.0, 0.0, 0.0)),
      CameraPosition(vtkMakeVec3(0.0, -6.0, 2.0)),
      CameraFocalPoint(vtkMakeVec3(0.0, 0.0, 0.0)),
      CameraViewUp(vtkMakeVec3(0.0, 0.0, 1.0)),
      CameraViewAngle(35.0),
      CameraParallelProjection(false),
      CameraParallelScale(1.0),
      CameraClippingNear(0.1),
      CameraClippingFar(100.0)
  {
  }

  void SetDataFileName(const char* fileName)
  {
    this->DataFileName = fileName ? fileName : "";
  }

  std::string GetDataFileName() const
  {
    return this->DataFileName;
  }

  void CaptureFrom(vtkActor* actor, vtkCamera* camera)
  {
    if (actor)
    {
      this->ActorColor = actor->GetProperty()->GetColor();
      const vtkMatrix4x4* matrix = actor->GetTransform()->GetMatrix();
      this->ActorTranslation = vtkMakeVec3(
        matrix->GetElement(0, 3),
        matrix->GetElement(1, 3),
        matrix->GetElement(2, 3));
    }
    if (camera)
    {
      this->CameraPosition = camera->GetPosition();
      this->CameraFocalPoint = camera->GetFocalPoint();
      this->CameraViewUp = camera->GetViewUp();
      this->CameraViewAngle = camera->GetViewAngle();
      this->CameraParallelProjection = camera->GetParallelProjection();
      this->CameraParallelScale = camera->GetParallelScale();
      camera->GetClippingRange(this->CameraClippingNear, this->CameraClippingFar);
    }
  }

  void ApplyTo(vtkActor* actor, vtkCamera* camera) const
  {
    if (actor)
    {
      actor->GetProperty()->SetColor(this->ActorColor.x, this->ActorColor.y, this->ActorColor.z);
      actor->GetTransform()->Identity();
      actor->GetTransform()->Translate(
        this->ActorTranslation.x,
        this->ActorTranslation.y,
        this->ActorTranslation.z);
    }
    if (camera)
    {
      camera->SetPosition(this->CameraPosition.x, this->CameraPosition.y, this->CameraPosition.z);
      camera->SetFocalPoint(this->CameraFocalPoint.x, this->CameraFocalPoint.y, this->CameraFocalPoint.z);
      camera->SetViewUp(this->CameraViewUp.x, this->CameraViewUp.y, this->CameraViewUp.z);
      camera->SetViewAngle(this->CameraViewAngle);
      camera->SetParallelProjection(this->CameraParallelProjection);
      camera->SetParallelScale(this->CameraParallelScale);
      camera->SetClippingRange(this->CameraClippingNear, this->CameraClippingFar);
    }
  }

  bool Save(const char* fileName) const
  {
    std::ofstream output(fileName ? fileName : "");
    if (!output)
    {
      return false;
    }

    output << "MiniVTKScene 1\n";
    output << "data " << this->DataFileName << "\n";
    output << "actor_color " << this->ActorColor.x << " " << this->ActorColor.y << " " << this->ActorColor.z << "\n";
    output << "actor_translation " << this->ActorTranslation.x << " " << this->ActorTranslation.y << " " << this->ActorTranslation.z << "\n";
    output << "camera_position " << this->CameraPosition.x << " " << this->CameraPosition.y << " " << this->CameraPosition.z << "\n";
    output << "camera_focal_point " << this->CameraFocalPoint.x << " " << this->CameraFocalPoint.y << " " << this->CameraFocalPoint.z << "\n";
    output << "camera_view_up " << this->CameraViewUp.x << " " << this->CameraViewUp.y << " " << this->CameraViewUp.z << "\n";
    output << "camera_view_angle " << this->CameraViewAngle << "\n";
    output << "camera_parallel_projection " << (this->CameraParallelProjection ? 1 : 0) << "\n";
    output << "camera_parallel_scale " << this->CameraParallelScale << "\n";
    output << "camera_clipping_range " << this->CameraClippingNear << " " << this->CameraClippingFar << "\n";
    return true;
  }

  bool Load(const char* fileName)
  {
    std::ifstream input(fileName ? fileName : "");
    if (!input)
    {
      return false;
    }

    std::string key;
    int version = 0;
    input >> key >> version;
    if (key != "MiniVTKScene" || version != 1)
    {
      return false;
    }

    while (input >> key)
    {
      if (key == "data")
      {
        input >> this->DataFileName;
      }
      else if (key == "actor_color")
      {
        input >> this->ActorColor.x >> this->ActorColor.y >> this->ActorColor.z;
      }
      else if (key == "actor_translation")
      {
        input >> this->ActorTranslation.x >> this->ActorTranslation.y >> this->ActorTranslation.z;
      }
      else if (key == "camera_position")
      {
        input >> this->CameraPosition.x >> this->CameraPosition.y >> this->CameraPosition.z;
      }
      else if (key == "camera_focal_point")
      {
        input >> this->CameraFocalPoint.x >> this->CameraFocalPoint.y >> this->CameraFocalPoint.z;
      }
      else if (key == "camera_view_up")
      {
        input >> this->CameraViewUp.x >> this->CameraViewUp.y >> this->CameraViewUp.z;
      }
      else if (key == "camera_view_angle")
      {
        input >> this->CameraViewAngle;
      }
      else if (key == "camera_parallel_projection")
      {
        int value = 0;
        input >> value;
        this->CameraParallelProjection = value != 0;
      }
      else if (key == "camera_parallel_scale")
      {
        input >> this->CameraParallelScale;
      }
      else if (key == "camera_clipping_range")
      {
        input >> this->CameraClippingNear >> this->CameraClippingFar;
      }
    }
    return true;
  }

private:
  std::string DataFileName;
  vtkVec3 ActorColor;
  vtkVec3 ActorTranslation;
  vtkVec3 CameraPosition;
  vtkVec3 CameraFocalPoint;
  vtkVec3 CameraViewUp;
  double CameraViewAngle;
  bool CameraParallelProjection;
  double CameraParallelScale;
  double CameraClippingNear;
  double CameraClippingFar;
};

#endif
