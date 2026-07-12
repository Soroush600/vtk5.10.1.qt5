#pragma once

#include "vtkBoundingBox.h"
#include "vtkDataObject.h"

class vtkDataSet : public vtkDataObject
{
public:
  static vtkDataSet* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkDataSet"))
    {
      return static_cast<vtkDataSet*>(object);
    }
    return 0;
  }

  virtual int GetNumberOfPoints() const
  {
    return 0;
  }

  virtual int GetNumberOfCells() const
  {
    return 0;
  }

  virtual vtkBoundingBox GetBounds() const
  {
    return vtkBoundingBox();
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkDataSet") ||
      this->vtkDataObject::IsA(typeName);
  }

protected:
  vtkDataSet()
  {
  }

  virtual ~vtkDataSet()
  {
  }
};
