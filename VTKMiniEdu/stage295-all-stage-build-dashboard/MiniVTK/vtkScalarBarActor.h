#pragma once

#include "vtkLookupTable.h"
#include "vtkProp.h"
#include "vtkTypes.h"

#include <string>
#include <vector>

class vtkScalarBarActor : public vtkProp
{
public:
  vtkScalarBarActor()
    : LookupTable(0)
    , Title("")
    , NumberOfLabels(5)
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkScalarBarActor") ||
      this->vtkProp::IsA(typeName);
  }

  void SetLookupTable(vtkLookupTable* lookupTable)
  {
    this->LookupTable = lookupTable;
  }

  vtkLookupTable* GetLookupTable() const
  {
    return this->LookupTable;
  }

  void SetTitle(const char* title)
  {
    this->Title = title ? title : "";
  }

  const char* GetTitle() const
  {
    return this->Title.c_str();
  }

  void SetNumberOfLabels(int count)
  {
    this->NumberOfLabels = count < 0 ? 0 : count;
  }

  int GetNumberOfLabels() const
  {
    return this->NumberOfLabels;
  }

  void BuildColorSegments(int count)
  {
    this->SegmentValues.clear();
    this->SegmentColors.clear();
    if (!this->LookupTable || count <= 0)
    {
      return;
    }

    double range[2];
    this->LookupTable->GetTableRange(range);
    for (int i = 0; i < count; ++i)
    {
      double t = 0.0;
      if (count > 1)
      {
        t = static_cast<double>(i) / static_cast<double>(count - 1);
      }
      const double value = range[0] + (range[1] - range[0]) * t;
      this->SegmentValues.push_back(value);
      this->SegmentColors.push_back(this->LookupTable->MapValue(value));
    }
  }

  int GetNumberOfColorSegments() const
  {
    return static_cast<int>(this->SegmentColors.size());
  }

  vtkVec3 GetColorSegment(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->SegmentColors.size()))
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->SegmentColors[static_cast<size_t>(index)];
  }

  double GetColorSegmentValue(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->SegmentValues.size()))
    {
      return 0.0;
    }
    return this->SegmentValues[static_cast<size_t>(index)];
  }

private:
  vtkLookupTable* LookupTable;
  std::string Title;
  int NumberOfLabels;
  std::vector<double> SegmentValues;
  std::vector<vtkVec3> SegmentColors;
};
