#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkMapper.h"
#include "vtkPolyDataAlgorithm.h"
#include "vtkPolyData.h"
#include "vtkSelection.h"

#include <vector>

class vtkPolyDataMapper : public vtkMapper
{
public:
  vtkPolyDataMapper() : Input(0), InputConnection(0) {}

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkPolyDataMapper") ||
      this->vtkMapper::IsA(typeName);
  }

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
    this->InputConnection = 0;
  }

  void SetInputConnection(vtkAlgorithmOutput* input)
  {
    this->InputConnection = input;
    this->Input = 0;
  }

  vtkPolyData* GetInput() const { return this->Input; }
  vtkAlgorithmOutput* GetInputConnection() const { return this->InputConnection; }

  void SetSelection(const vtkSelection* selection)
  {
    this->ClearSelection();
    if (!selection)
    {
      return;
    }

    for (int nodeIndex = 0; nodeIndex < selection->GetNumberOfNodes(); ++nodeIndex)
    {
      const vtkSelectionNode* node = selection->GetNode(nodeIndex);
      if (!node)
      {
        continue;
      }
      for (int idIndex = 0; idIndex < node->GetNumberOfIds(); ++idIndex)
      {
        if (node->GetFieldType() == vtkSelectionNode::CellSelection)
        {
          this->HighlightedCells.push_back(node->GetId(idIndex));
        }
        else if (node->GetFieldType() == vtkSelectionNode::PointSelection)
        {
          this->HighlightedPoints.push_back(node->GetId(idIndex));
        }
      }
    }
  }

  void ClearSelection()
  {
    this->HighlightedCells.clear();
    this->HighlightedPoints.clear();
  }

  int GetNumberOfHighlightedCells() const
  {
    return static_cast<int>(this->HighlightedCells.size());
  }

  int GetNumberOfHighlightedPoints() const
  {
    return static_cast<int>(this->HighlightedPoints.size());
  }

  bool IsCellHighlighted(int id) const
  {
    return this->ContainsId(this->HighlightedCells, id);
  }

  bool IsPointHighlighted(int id) const
  {
    return this->ContainsId(this->HighlightedPoints, id);
  }

  void Update()
  {
    if (this->InputConnection && this->InputConnection->GetProducer())
    {
      this->InputConnection->GetProducer()->Update();
      this->Input = this->InputConnection->GetProducer()->GetOutput();
    }
  }

  void Render(vtkProperty* property)
  {
    (void)property;
    this->Update();
  }

protected:
  bool ContainsId(const std::vector<int>& ids, int id) const
  {
    for (size_t i = 0; i < ids.size(); ++i)
    {
      if (ids[i] == id)
      {
        return true;
      }
    }
    return false;
  }

  vtkPolyData* Input;
  vtkAlgorithmOutput* InputConnection;
  std::vector<int> HighlightedCells;
  std::vector<int> HighlightedPoints;
};
