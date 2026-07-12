#pragma once

#include "vtkProp.h"
#include "vtkTextActor.h"

class vtkCornerAnnotation : public vtkProp
{
public:
  enum Corner
  {
    LowerLeft = 0,
    LowerRight = 1,
    UpperLeft = 2,
    UpperRight = 3
  };

  vtkCornerAnnotation()
    : Margin(4)
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkCornerAnnotation") ||
      this->vtkProp::IsA(typeName);
  }

  int GetNumberOfCorners() const
  {
    return 4;
  }

  void SetText(Corner corner, const char* text)
  {
    vtkTextActor* actor = this->GetTextActor(corner);
    if (actor)
    {
      actor->SetText(text);
    }
  }

  const char* GetText(Corner corner) const
  {
    const vtkTextActor* actor = this->GetTextActor(corner);
    return actor ? actor->GetText() : "";
  }

  vtkTextActor* GetTextActor(Corner corner)
  {
    const int index = static_cast<int>(corner);
    if (index < 0 || index >= 4)
    {
      return 0;
    }
    return &this->TextActors[index];
  }

  const vtkTextActor* GetTextActor(Corner corner) const
  {
    const int index = static_cast<int>(corner);
    if (index < 0 || index >= 4)
    {
      return 0;
    }
    return &this->TextActors[index];
  }

  void SetMargin(int margin)
  {
    this->Margin = margin < 0 ? 0 : margin;
  }

  int GetMargin() const
  {
    return this->Margin;
  }

  void UpdateTextPositions(int width, int height)
  {
    const int right = width - this->Margin;
    const int top = height - this->Margin;
    this->TextActors[LowerLeft].SetPosition(this->Margin, this->Margin);
    this->TextActors[LowerRight].SetPosition(right, this->Margin);
    this->TextActors[UpperLeft].SetPosition(this->Margin, top);
    this->TextActors[UpperRight].SetPosition(right, top);
  }

  void Render()
  {
    this->vtkProp::Render();
    for (int i = 0; i < 4; ++i)
    {
      this->TextActors[i].Render();
    }
  }

private:
  int Margin;
  vtkTextActor TextActors[4];
};
