#pragma once

#include "vtkProp.h"

#include <vector>

class vtkPropCollection
{
public:
  void AddItem(vtkProp* prop)
  {
    this->Items.push_back(prop);
  }

  int GetNumberOfItems() const
  {
    return static_cast<int>(this->Items.size());
  }

  vtkProp* GetItemAsObject(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Items.size()))
    {
      return 0;
    }
    return this->Items[static_cast<size_t>(index)];
  }

  void RemoveAllItems()
  {
    this->Items.clear();
  }

private:
  std::vector<vtkProp*> Items;
};
