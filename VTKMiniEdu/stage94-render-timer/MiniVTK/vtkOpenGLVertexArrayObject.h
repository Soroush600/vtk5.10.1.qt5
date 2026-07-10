#pragma once

#include "vtkOpenGLBufferObject.h"

#include <cstddef>
#include <string>
#include <vector>

class vtkOpenGLVertexArrayObject
{
public:
  vtkOpenGLVertexArrayObject()
    : Bound(false)
  {
  }

  void Bind()
  {
    this->Bound = true;
  }

  void Release()
  {
    this->Bound = false;
  }

  bool GetIsBound() const { return this->Bound; }

  void AddAttributeArray(const char* name, vtkOpenGLBufferObject* buffer, int numberOfComponents)
  {
    if (!name || !buffer || numberOfComponents <= 0)
    {
      return;
    }

    for (size_t i = 0; i < this->Attributes.size(); ++i)
    {
      if (this->Attributes[i].Name == name)
      {
        this->Attributes[i].Buffer = buffer;
        this->Attributes[i].NumberOfComponents = numberOfComponents;
        return;
      }
    }

    Attribute attribute;
    attribute.Name = name;
    attribute.Buffer = buffer;
    attribute.NumberOfComponents = numberOfComponents;
    this->Attributes.push_back(attribute);
  }

  int GetNumberOfAttributes() const
  {
    return static_cast<int>(this->Attributes.size());
  }

  bool HasAttribute(const char* name) const
  {
    return this->FindAttribute(name) != 0;
  }

  int GetAttributeComponents(const char* name) const
  {
    const Attribute* attribute = this->FindAttribute(name);
    return attribute ? attribute->NumberOfComponents : 0;
  }

  vtkOpenGLBufferObject* GetAttributeBuffer(const char* name) const
  {
    const Attribute* attribute = this->FindAttribute(name);
    return attribute ? attribute->Buffer : 0;
  }

private:
  struct Attribute
  {
    std::string Name;
    vtkOpenGLBufferObject* Buffer;
    int NumberOfComponents;
  };

  const Attribute* FindAttribute(const char* name) const
  {
    if (!name)
    {
      return 0;
    }
    for (size_t i = 0; i < this->Attributes.size(); ++i)
    {
      if (this->Attributes[i].Name == name)
      {
        return &this->Attributes[i];
      }
    }
    return 0;
  }

  bool Bound;
  std::vector<Attribute> Attributes;
};
