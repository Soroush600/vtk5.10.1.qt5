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

  virtual bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkObjectBase");
  }

protected:
  vtkObjectBase() : ReferenceCount(1) {}
  virtual ~vtkObjectBase() {}

  bool StringEquals(const char* a, const char* b) const
  {
    if (!a || !b)
    {
      return false;
    }
    while (*a && *b)
    {
      if (*a != *b)
      {
        return false;
      }
      ++a;
      ++b;
    }
    return *a == *b;
  }

private:
  int ReferenceCount;
};
