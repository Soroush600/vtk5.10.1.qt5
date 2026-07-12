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

  vtkDataArray* GetArray(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Arrays.size()))
    {
      return 0;
    }
    return this->Arrays[static_cast<size_t>(index)];
  }

  const char* GetArrayName(int index) const
  {
    vtkDataArray* array = this->GetArray(index);
    return array ? array->GetName() : "";
  }

  int GetArrayIndex(const char* name) const
  {
    const std::string target = name ? name : "";
    for (size_t i = 0; i < this->Arrays.size(); ++i)
    {
      vtkDataArray* array = this->Arrays[i];
      if (array && target == array->GetName())
      {
        return static_cast<int>(i);
      }
    }
    return -1;
  }

  bool HasArray(const char* name) const
  {
    return this->GetArrayIndex(name) >= 0;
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

  bool RemoveArray(const char* name)
  {
    const int index = this->GetArrayIndex(name);
    if (index < 0)
    {
      return false;
    }
    vtkDataArray* array = this->Arrays[static_cast<size_t>(index)];
    this->Arrays.erase(this->Arrays.begin() + index);
    this->ClearRoleIfMatches(array);
    this->InvokeModified();
    return true;
  }

  void Clear()
  {
    this->Arrays.clear();
    this->Scalars = 0;
    this->Normals = 0;
    this->TCoords = 0;
    this->InvokeModified();
  }

  void CopyAttributeRolesFrom(const vtkDataSetAttributes* input)
  {
    this->Clear();
    if (!input)
    {
      return;
    }
    this->SetScalars(input->GetScalars());
    this->SetNormals(input->GetNormals());
    this->SetTCoords(input->GetTCoords());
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

  void ClearRoleIfMatches(vtkDataArray* array)
  {
    if (this->Scalars == array)
    {
      this->Scalars = 0;
    }
    if (this->Normals == array)
    {
      this->Normals = 0;
    }
    if (this->TCoords == array)
    {
      this->TCoords = 0;
    }
  }

  std::vector<vtkDataArray*> Arrays;
  vtkDataArray* Scalars;
  vtkDataArray* Normals;
  vtkDataArray* TCoords;
  void (*ModifiedCallback)(void*);
  void* ModifiedCallbackData;
};

#endif
