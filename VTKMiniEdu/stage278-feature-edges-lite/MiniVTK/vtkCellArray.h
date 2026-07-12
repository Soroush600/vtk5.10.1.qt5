#pragma once

#include <cstddef>
#include <vector>

class vtkCellArray
{
public:
  void InsertNextCell(int numberOfIds, const int* ids)
  {
    std::vector<int> cell;
    for (int i = 0; i < numberOfIds; ++i)
    {
      cell.push_back(ids[i]);
    }
    this->Cells.push_back(cell);
  }

  int GetNumberOfCells() const
  {
    return static_cast<int>(this->Cells.size());
  }

  int GetNumberOfIds(int cellIndex) const
  {
    if (cellIndex < 0 || cellIndex >= static_cast<int>(this->Cells.size()))
    {
      return 0;
    }
    return static_cast<int>(this->Cells[static_cast<size_t>(cellIndex)].size());
  }

  int GetId(int cellIndex, int pointIndex) const
  {
    return this->Cells[static_cast<size_t>(cellIndex)][static_cast<size_t>(pointIndex)];
  }

  void Reset()
  {
    this->Cells.clear();
  }

private:
  std::vector<std::vector<int> > Cells;
};
