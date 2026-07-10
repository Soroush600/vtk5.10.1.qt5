#ifndef MINI_VTK_DATA_SET_ATTRIBUTES_H
#define MINI_VTK_DATA_SET_ATTRIBUTES_H

#include "vtkDataArray.h"

#include <string>
#include <vector>

class vtkDataSetAttributes
{
public:
  vtkDataSetAttributes()
    : Arrays()
    , Scalars(0)
    , Normals(0)
    , TCoords(0)
    , ModifiedCallback(0)
    , ModifiedCallbackData(0)
  {
  }

  void SetModifiedCallback(void (*callback)(void*), void* data)
  {
    this->ModifiedCallback = callback;
    this->ModifiedCallbackData = data;
  }

  void AddArray(vtkDataArray* array)
  {
    if (!array)
    {
      return;
    }
    if (!this->ContainsArray(array))
    {
      this->Arrays.push_back(array);
      this->InvokeModified();
    }
  }

  vtkDataArray* GetArray(const char* name) const
  {
    const std::string target = name ? name : "";
    for (size_t i = 0; i < this->Arrays.size(); ++i)
    {
      vtkDataArray* array = this->Arrays[i];
      if (array && target == array->GetName())
      {
        return array;
      }
    }
    return 0;
  }

  int GetNumberOfArrays() const
  {
    return static_cast<int>(this->Arrays.size());
  }

  void SetScalars(vtkDataArray* scalars)
  {
    this->Scalars = scalars;
    this->AddArray(scalars);
    this->InvokeModified();
  }

  vtkDataArray* GetScalars() const
  {
    return this->Scalars;
  }

  void SetNormals(vtkDataArray* normals)
  {
    this->Normals = normals;
    this->AddArray(normals);
    this->InvokeModified();
  }

  vtkDataArray* GetNormals() const
  {
    return this->Normals;
  }

  void SetTCoords(vtkDataArray* tcoords)
  {
    this->TCoords = tcoords;
    this->AddArray(tcoords);
    this->InvokeModified();
  }

  vtkDataArray* GetTCoords() const
  {
    return this->TCoords;
  }

  void Clear()
  {
    this->Arrays.clear();
    this->Scalars = 0;
    this->Normals = 0;
    this->TCoords = 0;
    this->InvokeModified();
  }

  void ShallowCopy(const vtkDataSetAttributes* input)
  {
    this->Arrays.clear();
    this->Scalars = 0;
    this->Normals = 0;
    this->TCoords = 0;
    if (input)
    {
      this->Arrays = input->Arrays;
      this->Scalars = input->Scalars;
      this->Normals = input->Normals;
      this->TCoords = input->TCoords;
    }
    this->InvokeModified();
  }

  void DeepCopy(const vtkDataSetAttributes* input, std::vector<vtkDataArray*>* ownedArrays)
  {
    this->Arrays.clear();
    this->Scalars = 0;
    this->Normals = 0;
    this->TCoords = 0;
    if (input)
    {
      for (size_t i = 0; i < input->Arrays.size(); ++i)
      {
        vtkDataArray* source = input->Arrays[i];
        if (!source)
        {
          continue;
        }
        vtkDataArray* copy = source->NewDeepCopy();
        if (ownedArrays)
        {
          ownedArrays->push_back(copy);
        }
        this->Arrays.push_back(copy);
        if (source == input->Scalars)
        {
          this->Scalars = copy;
        }
        if (source == input->Normals)
        {
          this->Normals = copy;
        }
        if (source == input->TCoords)
        {
          this->TCoords = copy;
        }
      }
    }
    this->InvokeModified();
  }

protected:
  void InvokeModified()
  {
    if (this->ModifiedCallback)
    {
      this->ModifiedCallback(this->ModifiedCallbackData);
    }
  }

private:
  bool ContainsArray(vtkDataArray* array) const
  {
    for (size_t i = 0; i < this->Arrays.size(); ++i)
    {
      if (this->Arrays[i] == array)
      {
        return true;
      }
    }
    return false;
  }

  std::vector<vtkDataArray*> Arrays;
  vtkDataArray* Scalars;
  vtkDataArray* Normals;
  vtkDataArray* TCoords;
  void (*ModifiedCallback)(void*);
  void* ModifiedCallbackData;
};

#endif
