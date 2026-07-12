#pragma once

#include "vtkInteractorStyleRubberBandPick.h"
#include "vtkInteractorStyleTrackballActor.h"
#include "vtkInteractorStyleTrackballCamera.h"

class vtkInteractorStyleSwitch
{
public:
  enum StyleType
  {
    NoStyle = 0,
    TrackballCameraStyle,
    RubberBandPickStyle,
    TrackballActorStyle
  };

  vtkInteractorStyleSwitch()
    : CameraStyle(0)
    , RubberBandStyle(0)
    , ActorStyle(0)
    , ActiveStyle(NoStyle)
  {
  }

  void SetTrackballCameraStyle(vtkInteractorStyleTrackballCamera* style)
  {
    this->CameraStyle = style;
  }

  vtkInteractorStyleTrackballCamera* GetTrackballCameraStyle() const
  {
    return this->CameraStyle;
  }

  void SetRubberBandPickStyle(vtkInteractorStyleRubberBandPick* style)
  {
    this->RubberBandStyle = style;
  }

  vtkInteractorStyleRubberBandPick* GetRubberBandPickStyle() const
  {
    return this->RubberBandStyle;
  }

  void SetTrackballActorStyle(vtkInteractorStyleTrackballActor* style)
  {
    this->ActorStyle = style;
  }

  vtkInteractorStyleTrackballActor* GetTrackballActorStyle() const
  {
    return this->ActorStyle;
  }

  void SetActiveStyle(StyleType style)
  {
    this->ActiveStyle = style;
  }

  StyleType GetActiveStyle() const
  {
    return this->ActiveStyle;
  }

  void OnLeftButtonDown(int x, int y)
  {
    if (this->ActiveStyle == TrackballCameraStyle && this->CameraStyle)
    {
      this->CameraStyle->OnLeftButtonDown(x, y);
    }
    else if (this->ActiveStyle == RubberBandPickStyle && this->RubberBandStyle)
    {
      this->RubberBandStyle->OnLeftButtonDown(x, y);
    }
    else if (this->ActiveStyle == TrackballActorStyle && this->ActorStyle)
    {
      this->ActorStyle->OnLeftButtonDown(x, y);
    }
  }

  void OnMouseMove(int x, int y)
  {
    if (this->ActiveStyle == TrackballCameraStyle && this->CameraStyle)
    {
      this->CameraStyle->OnMouseMove(x, y);
    }
    else if (this->ActiveStyle == RubberBandPickStyle && this->RubberBandStyle)
    {
      this->RubberBandStyle->OnMouseMove(x, y);
    }
    else if (this->ActiveStyle == TrackballActorStyle && this->ActorStyle)
    {
      this->ActorStyle->OnMouseMove(x, y);
    }
  }

  void OnLeftButtonUp(int x, int y)
  {
    if (this->ActiveStyle == TrackballCameraStyle && this->CameraStyle)
    {
      this->CameraStyle->OnLeftButtonUp(x, y);
    }
    else if (this->ActiveStyle == RubberBandPickStyle && this->RubberBandStyle)
    {
      this->RubberBandStyle->OnLeftButtonUp(x, y);
    }
    else if (this->ActiveStyle == TrackballActorStyle && this->ActorStyle)
    {
      this->ActorStyle->OnLeftButtonUp(x, y);
    }
  }

  void OnMouseWheelForward()
  {
    if (this->ActiveStyle == TrackballCameraStyle && this->CameraStyle)
    {
      this->CameraStyle->OnMouseWheelForward();
    }
  }

  void OnMouseWheelBackward()
  {
    if (this->ActiveStyle == TrackballCameraStyle && this->CameraStyle)
    {
      this->CameraStyle->OnMouseWheelBackward();
    }
  }

private:
  vtkInteractorStyleTrackballCamera* CameraStyle;
  vtkInteractorStyleRubberBandPick* RubberBandStyle;
  vtkInteractorStyleTrackballActor* ActorStyle;
  StyleType ActiveStyle;
};
