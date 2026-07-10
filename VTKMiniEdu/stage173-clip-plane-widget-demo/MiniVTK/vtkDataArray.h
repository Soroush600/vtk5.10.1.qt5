#ifndef MINI_VTK_DATA_ARRAY_H
#define MINI_VTK_DATA_ARRAY_H

#include <string>

class vtkDataArray
{
public:
  vtkDataArray()
    : Name()
    , NumberOfComponents(1)
  {
  }

  virtual ~vtkDataArray()
  {
  }

  void SetName(const char* name)
  {
    this->Name = name ? name : "";
  }

  const char* GetName() const
  {
    return this->Name.c_str();
  }

  void SetNumberOfComponents(int components)
  {
    if (components < 1)
    {
      components = 1;
    }
    this->NumberOfComponents = components;
  }

  int GetNumberOfComponents() const
  {
    return this->NumberOfComponents;
  }

  virtual int GetNumberOfTuples() const = 0;
  virtual double GetComponent(int tuple, int component) const = 0;
  virtual void SetComponent(int tuple, int component, double value) = 0;
  virtual vtkDataArray* NewDeepCopy() const = 0;

protected:
  std::string Name;
  int NumberOfComponents;
};

#endif
