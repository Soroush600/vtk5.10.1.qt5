#pragma once

#include "vtkActor.h"
#include "vtkBoundingBox.h"
#include "vtkProp3D.h"

#include <vector>

class vtkAssembly : public vtkProp3D
{
public:
  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkAssembly") ||
      this->vtkProp3D::IsA(typeName);
  }

  void AddPart(vtkProp3D* part)
  {
    this->Parts.push_back(part);
  }

  int GetNumberOfParts() const
  {
    return static_cast<int>(this->Parts.size());
  }

  vtkProp3D* GetPart(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Parts.size()))
    {
      return 0;
    }
    return this->Parts[static_cast<size_t>(index)];
  }

  vtkBoundingBox GetBounds()
  {
    vtkBoundingBox bounds;
    for (size_t i = 0; i < this->Parts.size(); ++i)
    {
      vtkBoundingBox childBounds = this->GetChildBounds(this->Parts[i]);
      if (!childBounds.IsValid())
      {
        continue;
      }
      bounds.AddPoint(this->GetTransform()->TransformPoint(childBounds.GetMin()));
      bounds.AddPoint(this->GetTransform()->TransformPoint(childBounds.GetMax()));
    }
    return bounds;
  }

private:
  vtkBoundingBox GetChildBounds(vtkProp3D* part)
  {
    if (!part)
    {
      return vtkBoundingBox();
    }
    if (part->IsA("vtkActor"))
    {
      return static_cast<vtkActor*>(part)->GetBounds();
    }
    if (part->IsA("vtkAssembly"))
    {
      return static_cast<vtkAssembly*>(part)->GetBounds();
    }
    return vtkBoundingBox();
  }

  std::vector<vtkProp3D*> Parts;
};
