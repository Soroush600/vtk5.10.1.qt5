#pragma once

#include <vector>

class vtkSelectionNode
{
public:
  enum FieldType
  {
    ActorSelection = 0,
    CellSelection = 1,
    PointSelection = 2
  };

  enum ContentType
  {
    HardwareIdSelection = 0,
    CellIdSelection = 1,
    PointIdSelection = 2
  };

  vtkSelectionNode()
    : Field(ActorSelection)
    , Content(HardwareIdSelection)
  {
  }

  void SetFieldType(FieldType field)
  {
    this->Field = field;
  }

  FieldType GetFieldType() const
  {
    return this->Field;
  }

  void SetContentType(ContentType content)
  {
    this->Content = content;
  }

  ContentType GetContentType() const
  {
    return this->Content;
  }

  void AddId(int id)
  {
    this->Ids.push_back(id);
  }

  int GetNumberOfIds() const
  {
    return static_cast<int>(this->Ids.size());
  }

  int GetId(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Ids.size()))
    {
      return -1;
    }
    return this->Ids[static_cast<size_t>(index)];
  }

  void ClearIds()
  {
    this->Ids.clear();
  }

private:
  FieldType Field;
  ContentType Content;
  std::vector<int> Ids;
};
