#pragma once

#include "vtkProp.h"
#include "vtkTypes.h"

#include <string>

class vtkTextActor : public vtkProp
{
public:
  vtkTextActor()
    : Text("")
    , PositionX(0)
    , PositionY(0)
    , Color(vtkMakeVec3(1.0, 1.0, 1.0))
    , FontSize(12)
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkTextActor") ||
      this->vtkProp::IsA(typeName);
  }

  void SetText(const char* text)
  {
    this->Text = text ? text : "";
  }

  const char* GetText() const
  {
    return this->Text.c_str();
  }

  void SetPosition(int x, int y)
  {
    this->PositionX = x;
    this->PositionY = y;
  }

  int GetPositionX() const
  {
    return this->PositionX;
  }

  int GetPositionY() const
  {
    return this->PositionY;
  }

  void SetColor(double r, double g, double b)
  {
    this->Color = vtkMakeVec3(r, g, b);
  }

  vtkVec3 GetColor() const
  {
    return this->Color;
  }

  void SetFontSize(int size)
  {
    this->FontSize = size < 1 ? 1 : size;
  }

  int GetFontSize() const
  {
    return this->FontSize;
  }

private:
  std::string Text;
  int PositionX;
  int PositionY;
  vtkVec3 Color;
  int FontSize;
};
