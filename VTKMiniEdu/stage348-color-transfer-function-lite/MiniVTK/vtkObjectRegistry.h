#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkObjectRegistry
{
public:
  vtkObjectRegistry()
  {
  }

  void RegisterObject(void* object, const char* className)
  {
    if (!object || this->Contains(object))
    {
      return;
    }

    Record record;
    record.Object = object;
    record.ClassName = className ? className : "";
    this->Objects.push_back(record);
  }

  void UnRegisterObject(void* object)
  {
    for (std::vector<Record>::iterator it = this->Objects.begin(); it != this->Objects.end(); ++it)
    {
      if (it->Object == object)
      {
        this->Objects.erase(it);
        return;
      }
    }
  }

  bool Contains(void* object) const
  {
    return this->FindRecord(object) != 0;
  }

  int GetNumberOfObjects() const
  {
    return static_cast<int>(this->Objects.size());
  }

  int GetNumberOfObjects(const char* className) const
  {
    const std::string name = className ? className : "";
    int count = 0;
    for (std::size_t i = 0; i < this->Objects.size(); ++i)
    {
      if (this->Objects[i].ClassName == name)
      {
        ++count;
      }
    }
    return count;
  }

  const char* GetClassName(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Objects.size()))
    {
      return "";
    }
    return this->Objects[static_cast<std::size_t>(index)].ClassName.c_str();
  }

  std::string BuildSummary() const
  {
    std::vector<std::string> classNames;
    std::ostringstream summary;

    for (std::size_t i = 0; i < this->Objects.size(); ++i)
    {
      const std::string& className = this->Objects[i].ClassName;
      if (this->HasClassName(classNames, className))
      {
        continue;
      }
      classNames.push_back(className);
      if (classNames.size() > 1)
      {
        summary << "\n";
      }
      summary << className << ": " << this->GetNumberOfObjects(className.c_str());
    }
    return summary.str();
  }

private:
  struct Record
  {
    void* Object;
    std::string ClassName;
  };

  const Record* FindRecord(void* object) const
  {
    for (std::size_t i = 0; i < this->Objects.size(); ++i)
    {
      if (this->Objects[i].Object == object)
      {
        return &this->Objects[i];
      }
    }
    return 0;
  }

  bool HasClassName(const std::vector<std::string>& names, const std::string& name) const
  {
    for (std::size_t i = 0; i < names.size(); ++i)
    {
      if (names[i] == name)
      {
        return true;
      }
    }
    return false;
  }

  std::vector<Record> Objects;
};
