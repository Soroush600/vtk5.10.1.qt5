#pragma once

#include "vtkTextActor.h"
#include "vtkTypes.h"

#include <iomanip>
#include <sstream>

class vtkMeasurementWidget
{
public:
  vtkMeasurementWidget()
    : Point1(vtkMakeVec3(0.0, 0.0, 0.0)),
      Point2(vtkMakeVec3(0.0, 0.0, 0.0))
  {
    this->UpdateLabel();
  }

  void SetPoint1(double x, double y, double z)
  {
    this->Point1 = vtkMakeVec3(x, y, z);
    this->UpdateLabel();
  }

  vtkVec3 GetPoint1() const { return this->Point1; }

  void SetPoint2(double x, double y, double z)
  {
    this->Point2 = vtkMakeVec3(x, y, z);
    this->UpdateLabel();
  }

  vtkVec3 GetPoint2() const { return this->Point2; }

  void MovePoint1(double x, double y, double z)
  {
    this->SetPoint1(x, y, z);
  }

  void MovePoint2(double x, double y, double z)
  {
    this->SetPoint2(x, y, z);
  }

  double GetDistance() const
  {
    return vtkLength(vtkSubtract(this->Point2, this->Point1));
  }

  vtkTextActor* GetLabelActor()
  {
    return &this->LabelActor;
  }

private:
  void UpdateLabel()
  {
    std::ostringstream text;
    text << std::fixed << std::setprecision(2) << this->GetDistance();
    this->LabelActor.SetText(text.str().c_str());

    const vtkVec3 midpoint = vtkScale(vtkAdd(this->Point1, this->Point2), 0.5);
    this->LabelActor.SetPosition(static_cast<int>(midpoint.x), static_cast<int>(midpoint.y));
  }

  vtkVec3 Point1;
  vtkVec3 Point2;
  vtkTextActor LabelActor;
};
