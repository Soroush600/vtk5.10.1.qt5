#pragma once

#include "vtkObject.h"

#include <array>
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
      this->StringValues.find(normalized) != this->StringValues.end() ||
      this->ExtentValues.find(normalized) != this->ExtentValues.end();
  }

  void SetExtent(const char* key, const int extent[6])
  {
    std::array<int, 6> value;
    for (int i = 0; i < 6; ++i)
    {
      value[static_cast<size_t>(i)] = extent ? extent[i] : 0;
    }
    this->ExtentValues[this->NormalizeKey(key)] = value;
    this->Modified();
  }

  void GetExtent(const char* key, int output[6], const int defaultValue[6]) const
  {
    std::map<std::string, std::array<int, 6> >::const_iterator it =
      this->ExtentValues.find(this->NormalizeKey(key));
    for (int i = 0; i < 6; ++i)
    {
      if (it == this->ExtentValues.end())
      {
        output[i] = defaultValue ? defaultValue[i] : 0;
      }
      else
      {
        output[i] = it->second[static_cast<size_t>(i)];
      }
    }
  }

  void Clear()
  {
    this->IntegerValues.clear();
    this->StringValues.clear();
    this->ExtentValues.clear();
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
  std::map<std::string, std::array<int, 6> > ExtentValues;
};
