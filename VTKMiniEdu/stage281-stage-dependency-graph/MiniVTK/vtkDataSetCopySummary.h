#ifndef MINI_VTK_DATA_SET_COPY_SUMMARY_H
#define MINI_VTK_DATA_SET_COPY_SUMMARY_H

#include <sstream>
#include <string>

class vtkDataSetCopySummary
{
public:
  vtkDataSetCopySummary()
  {
  }

  int GetNumberOfEntries() const
  {
    return 3;
  }

  std::string GetEntryName(int index) const
  {
    const Entry* entry = this->GetEntry(index);
    return entry ? std::string(entry->Name) : std::string();
  }

  bool CopiesGeometry(const char* name) const
  {
    const Entry* entry = this->FindEntry(name);
    return entry ? entry->Geometry : false;
  }

  bool CopiesTopology(const char* name) const
  {
    const Entry* entry = this->FindEntry(name);
    return entry ? entry->Topology : false;
  }

  bool CopiesAttributes(const char* name) const
  {
    const Entry* entry = this->FindEntry(name);
    return entry ? entry->Attributes : false;
  }

  bool OwnsAttributeCopies(const char* name) const
  {
    const Entry* entry = this->FindEntry(name);
    return entry ? entry->OwnsAttributes : false;
  }

  std::string BuildText() const
  {
    std::ostringstream text;
    text << "数据集复制语义\n";
    text << "CopyStructure：结构拷贝，只复制几何点和拓扑，不复制属性数组。\n";
    text << "ShallowCopy：浅拷贝，复制结构并共享属性数组指针。\n";
    text << "DeepCopy：深拷贝，复制结构并创建独立属性数组副本。\n";
    return text.str();
  }

private:
  struct Entry
  {
    const char* Name;
    bool Geometry;
    bool Topology;
    bool Attributes;
    bool OwnsAttributes;
  };

  const Entry* GetEntry(int index) const
  {
    static const Entry entries[] = {
      { "CopyStructure", true, true, false, false },
      { "ShallowCopy", true, true, true, false },
      { "DeepCopy", true, true, true, true }
    };

    if (index < 0 || index >= 3)
    {
      return 0;
    }
    return &entries[index];
  }

  const Entry* FindEntry(const char* name) const
  {
    if (!name)
    {
      return 0;
    }
    for (int i = 0; i < this->GetNumberOfEntries(); ++i)
    {
      const Entry* entry = this->GetEntry(i);
      if (entry && std::string(entry->Name) == name)
      {
        return entry;
      }
    }
    return 0;
  }
};

#endif
