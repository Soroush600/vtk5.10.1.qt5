#pragma once

#include <cstring>

class vtkProp
{
public:
  vtkProp()
    : RenderCount(0)
  {
  }

  virtual ~vtkProp() {}

  virtual bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkProp");
  }

  virtual void Render()
  {
    this->MarkRendered();
  }

  int GetRenderCount() const
  {
    return this->RenderCount;
  }

protected:
  void MarkRendered()
  {
    ++this->RenderCount;
  }

  bool StringEquals(const char* a, const char* b) const
  {
    return a && b && std::strcmp(a, b) == 0;
  }

private:
  int RenderCount;
};
