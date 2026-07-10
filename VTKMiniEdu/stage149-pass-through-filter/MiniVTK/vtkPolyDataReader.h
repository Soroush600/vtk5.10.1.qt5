#ifndef MINI_VTK_POLY_DATA_READER_H
#define MINI_VTK_POLY_DATA_READER_H

#include "vtkPolyDataAlgorithm.h"

#include <fstream>
#include <string>

class vtkPolyDataReader : public vtkPolyDataAlgorithm
{
public:
  static vtkPolyDataReader* New()
  {
    return new vtkPolyDataReader();
  }

  vtkPolyDataReader()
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
    return this->StringEquals(typeName, "vtkPolyDataReader") ||
      this->vtkPolyDataAlgorithm::IsA(typeName);
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (this->FileName.empty())
    {
      this->ReportError("FileName is empty");
      return;
    }

    std::ifstream input(this->FileName.c_str());
    if (!input)
    {
      this->ReportError(std::string("Could not open file: ") + this->FileName);
      return;
    }

    std::string section;
    int count = 0;
    while (input >> section >> count)
    {
      if (section == "POINTS")
      {
        this->ReadPoints(input, count);
      }
      else if (section == "TRIANGLES")
      {
        this->ReadTriangles(input, count);
      }
      else
      {
        break;
      }
    }
  }

private:
  void ReadPoints(std::istream& input, int count)
  {
    for (int i = 0; i < count; ++i)
    {
      double x = 0.0;
      double y = 0.0;
      double z = 0.0;
      input >> x >> y >> z;
      this->Output.AddPoint(x, y, z);
    }
  }

  void ReadTriangles(std::istream& input, int count)
  {
    for (int i = 0; i < count; ++i)
    {
      int a = 0;
      int b = 0;
      int c = 0;
      input >> a >> b >> c;
      this->Output.AddTriangle(a, b, c);
    }
  }

  std::string FileName;
};

#endif
