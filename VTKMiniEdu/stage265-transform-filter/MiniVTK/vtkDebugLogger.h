#pragma once

#include <string>
#include <vector>

struct vtkDebugLogEntry
{
  std::string Category;
  std::string Message;
};

class vtkDebugLogger
{
public:
  void Log(const char* category, const char* message)
  {
    vtkDebugLogEntry entry;
    entry.Category = category ? category : "";
    entry.Message = message ? message : "";
    this->Entries.push_back(entry);
  }

  int GetNumberOfEntries() const
  {
    return static_cast<int>(this->Entries.size());
  }

  int GetNumberOfEntries(const char* category) const
  {
    const std::string target = category ? category : "";
    int count = 0;
    for (size_t i = 0; i < this->Entries.size(); ++i)
    {
      if (this->Entries[i].Category == target)
      {
        ++count;
      }
    }
    return count;
  }

  vtkDebugLogEntry GetEntry(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Entries.size()))
    {
      return vtkDebugLogEntry();
    }
    return this->Entries[static_cast<size_t>(index)];
  }

  void Clear()
  {
    this->Entries.clear();
  }

private:
  std::vector<vtkDebugLogEntry> Entries;
};
