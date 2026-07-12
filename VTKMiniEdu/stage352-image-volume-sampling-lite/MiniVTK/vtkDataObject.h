#pragma once

#include "vtkFieldData.h"
#include "vtkObject.h"
#include "vtkTypes.h"

class vtkDataObject : public vtkObject
{
public:
  static vtkDataObject* New()
  {
    return new vtkDataObject();
  }

  static vtkDataObject* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkDataObject"))
    {
      return static_cast<vtkDataObject*>(object);
    }
    return 0;
  }

  virtual int GetDataObjectType() const
  {
    return VTK_DATA_OBJECT;
  }

  vtkFieldData* GetFieldData()
  {
    return &this->FieldData;
  }

  const vtkFieldData* GetFieldData() const
  {
    return &this->FieldData;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkDataObject") ||
      this->vtkObject::IsA(typeName);
  }

protected:
  vtkDataObject()
  {
  }

  virtual ~vtkDataObject()
  {
  }

private:
  vtkFieldData FieldData;
};
