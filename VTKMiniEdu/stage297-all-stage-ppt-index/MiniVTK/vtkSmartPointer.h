#pragma once

template <typename T>
class vtkSmartPointer
{
public:
  vtkSmartPointer() : Pointer(0) {}

  vtkSmartPointer(const vtkSmartPointer& other)
    : Pointer(other.Pointer)
  {
    this->Register();
  }

  ~vtkSmartPointer()
  {
    this->UnRegister();
  }

  static vtkSmartPointer<T> Take(T* pointer)
  {
    vtkSmartPointer<T> result;
    result.Pointer = pointer;
    return result;
  }

  vtkSmartPointer& operator=(const vtkSmartPointer& other)
  {
    if (this->Pointer == other.Pointer)
    {
      return *this;
    }
    this->UnRegister();
    this->Pointer = other.Pointer;
    this->Register();
    return *this;
  }

  T* GetPointer() const
  {
    return this->Pointer;
  }

  T* operator->() const
  {
    return this->Pointer;
  }

  operator bool() const
  {
    return this->Pointer != 0;
  }

private:
  void Register()
  {
    if (this->Pointer)
    {
      this->Pointer->Register();
    }
  }

  void UnRegister()
  {
    if (this->Pointer)
    {
      this->Pointer->UnRegister();
      this->Pointer = 0;
    }
  }

  T* Pointer;
};

