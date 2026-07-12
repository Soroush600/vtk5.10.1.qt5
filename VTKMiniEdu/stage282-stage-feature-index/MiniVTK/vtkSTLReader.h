#ifndef MINI_VTK_STL_READER_H
#define MINI_VTK_STL_READER_H

#include "vtkPolyDataAlgorithm.h"

#include <fstream>
#include <string>
#include <vector>

class vtkSTLReader : public vtkPolyDataAlgorithm
{
public:
  static vtkSTLReader* New()
  {
    return new vtkSTLReader();
  }

  vtkSTLReader()
    : FileName()
  {
  }

  void SetFileName(const char* fileName)
  {
    const std::string next = fileName ? fileName : "";
    if (this->FileName != next)
    {
      this->FileName = next;
      this->Modified();
    }
  }

  const char* GetFileName() const
  {
    return this->FileName.c_str();
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkSTLReader") ||
      this->vtkPolyDataAlgorithm::IsA(typeName);
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (this->FileName.empty())
    {
      return;
    }

    std::ifstream input(this->FileName.c_str());
    if (!input)
    {
      return;
    }

    std::string token;
    std::vector<int> facetPoints;
    facetPoints.reserve(3);
    while (input >> token)
    {
      if (token == "vertex")
      {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        input >> x >> y >> z;
        facetPoints.push_back(this->Output.AddPoint(x, y, z));
        if (facetPoints.size() == 3)
        {
          this->Output.AddTriangle(facetPoints[0], facetPoints[1], facetPoints[2]);
          facetPoints.clear();
        }
      }
    }
  }

private:
  std::string FileName;
};

#endif
