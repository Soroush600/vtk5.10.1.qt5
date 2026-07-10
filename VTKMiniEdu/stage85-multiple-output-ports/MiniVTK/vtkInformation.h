#pragma once

#include "vtkObject.h"

#include <map>
#include <string>

class vtkInformation : public vtkObject
{
public:
  void SetInteger(const char* key, int value)
  {
    this->IntegerValues[this->NormalizeKey(key)] = value;
    this->Modified();
  }

  int GetInteger(const char* key, int defaultValue = 0) const
  {
    std::map<std::string, int>::const_iterator it =
      this->IntegerValues.find(this->NormalizeKey(key));
    if (it == this->IntegerValues.end())
    {
      return defaultValue;
    }
    return it->second;
  }

  void SetString(const char* key, const char* value)
  {
    this->StringValues[this->NormalizeKey(key)] = value ? value : "";
    this->Modified();
  }

  const char* GetString(const char* key, const char* defaultValue = "") const
  {
    std::map<std::string, std::string>::const_iterator it =
      this->StringValues.find(this->NormalizeKey(key));
    if (it == this->StringValues.end())
    {
      return defaultValue ? defaultValue : "";
    }
    return it->second.c_str();
  }

  bool Has(const char* key) const
  {
    const std::string normalized = this->NormalizeKey(key);
    return this->IntegerValues.find(normalized) != this->IntegerValues.end() ||
      this->StringValues.find(normalized) != this->StringValues.end();
  }

  void Clear()
  {
    this->IntegerValues.clear();
    this->StringValues.clear();
    this->Modified();
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkInformation") ||
      this->vtkObject::IsA(typeName);
  }

private:
  std::string NormalizeKey(const char* key) const
  {
    return key ? key : "";
  }

  std::map<std::string, int> IntegerValues;
  std::map<std::string, std::string> StringValues;
};
