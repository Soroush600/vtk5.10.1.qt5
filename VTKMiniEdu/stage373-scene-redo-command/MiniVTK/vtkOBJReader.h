#ifndef MINI_VTK_OBJ_READER_H
#define MINI_VTK_OBJ_READER_H

#include "vtkPolyDataAlgorithm.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

class vtkOBJReader : public vtkPolyDataAlgorithm
{
public:
  static vtkOBJReader* New()
  {
    return new vtkOBJReader();
  }

  vtkOBJReader()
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
    return this->StringEquals(typeName, "vtkOBJReader") ||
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

    std::string line;
    while (std::getline(input, line))
    {
      this->ReadLine(line);
    }
  }

private:
  void ReadLine(const std::string& line)
  {
    std::istringstream stream(line);
    std::string tag;
    stream >> tag;
    if (tag == "v")
    {
      double x = 0.0;
      double y = 0.0;
      double z = 0.0;
      stream >> x >> y >> z;
      this->Output.AddPoint(x, y, z);
    }
    else if (tag == "f")
    {
      std::vector<int> pointIds;
      int id = 0;
      while (stream >> id)
      {
        pointIds.push_back(id - 1);
      }
      this->AddFaceTriangles(pointIds);
    }
  }

  void AddFaceTriangles(const std::vector<int>& pointIds)
  {
    if (pointIds.size() < 3)
    {
      return;
    }
    for (size_t i = 1; i + 1 < pointIds.size(); ++i)
    {
      this->Output.AddTriangle(pointIds[0], pointIds[i], pointIds[i + 1]);
    }
  }

  std::string FileName;
};

#endif
