#pragma once

template <typename T>
class vtkNew
{
public:
  vtkNew() : Pointer(T::New()) {}

  ~vtkNew()
  {
    if (this->Pointer)
    {
      this->Pointer->Delete();
      this->Pointer = 0;
    }
  }

  T* GetPointer() const
  {
    return this->Pointer;
  }

  T* operator->() const
  {
    return this->Pointer;
  }

  operator T*() const
  {
    return this->Pointer;
  }

private:
  vtkNew(const vtkNew&);
  void operator=(const vtkNew&);

  T* Pointer;
};

