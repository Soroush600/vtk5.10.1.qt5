#pragma once

class vtkObjectBase
{
public:
  static vtkObjectBase* New()
  {
    return new vtkObjectBase();
  }

  void Register()
  {
    ++this->ReferenceCount;
  }

  void UnRegister()
  {
    --this->ReferenceCount;
    if (this->ReferenceCount <= 0)
    {
      delete this;
    }
  }

  void Delete()
  {
    this->UnRegister();
  }

  int GetReferenceCount() const
  {
    return this->ReferenceCount;
  }

protected:
  vtkObjectBase() : ReferenceCount(1) {}
  virtual ~vtkObjectBase() {}

private:
  int ReferenceCount;
};

