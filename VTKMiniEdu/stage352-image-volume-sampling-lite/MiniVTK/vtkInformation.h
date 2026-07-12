#pragma once

#include "vtkInformationKey.h"
#include "vtkObject.h"

#include <array>
#include <map>
#include <string>
#include <vector>

class vtkInformation : public vtkObject
{
public:
  void SetInteger(const char* key, int value)
  {
    this->IntegerValues[this->NormalizeKey(key)] = value;
    this->Modified();
  }

  void SetInteger(const vtkInformationKey* key, int value)
  {
    this->SetInteger(this->NormalizeKey(key).c_str(), value);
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

  int GetInteger(const vtkInformationKey* key, int defaultValue = 0) const
  {
    return this->GetInteger(this->NormalizeKey(key).c_str(), defaultValue);
  }

  void SetString(const char* key, const char* value)
  {
    this->StringValues[this->NormalizeKey(key)] = value ? value : "";
    this->Modified();
  }

  void SetString(const vtkInformationKey* key, const char* value)
  {
    this->SetString(this->NormalizeKey(key).c_str(), value);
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

  const char* GetString(const vtkInformationKey* key, const char* defaultValue = "") const
  {
    return this->GetString(this->NormalizeKey(key).c_str(), defaultValue);
  }

  bool Has(const char* key) const
  {
    const std::string normalized = this->NormalizeKey(key);
    return this->IntegerValues.find(normalized) != this->IntegerValues.end() ||
      this->StringValues.find(normalized) != this->StringValues.end() ||
      this->ExtentValues.find(normalized) != this->ExtentValues.end();
  }

  bool Has(const vtkInformationKey* key) const
  {
    return this->Has(this->NormalizeKey(key).c_str());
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

  void SetExtent(const vtkInformationKey* key, const int extent[6])
  {
    this->SetExtent(this->NormalizeKey(key).c_str(), extent);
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

  void GetExtent(const vtkInformationKey* key, int output[6], const int defaultValue[6]) const
  {
    this->GetExtent(this->NormalizeKey(key).c_str(), output, defaultValue);
  }

  void SetDoubleVector(const vtkInformationKey* key, const double* values, int length)
  {
    if (length < 0)
    {
      length = 0;
    }
    std::vector<double> stored(static_cast<size_t>(length), 0.0);
    for (int i = 0; i < length; ++i)
    {
      stored[static_cast<size_t>(i)] = values ? values[i] : 0.0;
    }
    this->DoubleVectorValues[this->NormalizeKey(key)] = stored;
    this->Modified();
  }

  void GetDoubleVector(const vtkInformationKey* key, double* output, const double* defaultValue, int length) const
  {
    std::map<std::string, std::vector<double> >::const_iterator it =
      this->DoubleVectorValues.find(this->NormalizeKey(key));
    for (int i = 0; i < length; ++i)
    {
      if (it == this->DoubleVectorValues.end() || i >= static_cast<int>(it->second.size()))
      {
        output[i] = defaultValue ? defaultValue[i] : 0.0;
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
    this->DoubleVectorValues.clear();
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

  std::string NormalizeKey(const vtkInformationKey* key) const
  {
    return key ? key->GetFullName() : "";
  }

  std::map<std::string, int> IntegerValues;
  std::map<std::string, std::string> StringValues;
  std::map<std::string, std::array<int, 6> > ExtentValues;
  std::map<std::string, std::vector<double> > DoubleVectorValues;
};
