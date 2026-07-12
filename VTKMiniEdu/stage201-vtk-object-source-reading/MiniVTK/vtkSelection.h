#pragma once

#include "vtkSelectionNode.h"

#include <vector>

class vtkSelection
{
public:
  void AddNode(const vtkSelectionNode& node)
  {
    this->Nodes.push_back(node);
  }

  int GetNumberOfNodes() const
  {
    return static_cast<int>(this->Nodes.size());
  }

  vtkSelectionNode* GetNode(int index)
  {
    if (index < 0 || index >= static_cast<int>(this->Nodes.size()))
    {
      return 0;
    }
    return &this->Nodes[static_cast<size_t>(index)];
  }

  const vtkSelectionNode* GetNode(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Nodes.size()))
    {
      return 0;
    }
    return &this->Nodes[static_cast<size_t>(index)];
  }

  void Clear()
  {
    this->Nodes.clear();
  }

private:
  std::vector<vtkSelectionNode> Nodes;
};
