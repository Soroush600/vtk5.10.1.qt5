#ifndef MINI_VTK_POLY_DATA_WRITER_H
#define MINI_VTK_POLY_DATA_WRITER_H

#include "vtkPolyData.h"

#include <fstream>
#include <string>

class vtkPolyDataWriter
{
public:
  static vtkPolyDataWriter* New()
  {
    return new vtkPolyDataWriter();
  }

  vtkPolyDataWriter()
    : FileName()
    , Input(0)
    , WriteCount(0)
  {
  }

  void SetFileName(const char* fileName)
  {
    this->FileName = fileName ? fileName : "";
  }

  const char* GetFileName() const
  {
    return this->FileName.c_str();
  }

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
  }

  vtkPolyData* GetInput() const
  {
    return this->Input;
  }

  void Write()
  {
    if (!this->Input || this->FileName.empty())
    {
      return;
    }

    std::ofstream output(this->FileName.c_str());
    if (!output)
    {
      return;
    }

    output << "POINTS " << this->Input->GetNumberOfPoints() << "\n";
    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 p = this->Input->GetPoint(i);
      output << p.x << " " << p.y << " " << p.z << "\n";
    }

    output << "TRIANGLES " << this->Input->GetNumberOfTriangles() << "\n";
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      output << tri[0] << " " << tri[1] << " " << tri[2] << "\n";
    }

    ++this->WriteCount;
  }

  int GetWriteCount() const
  {
    return this->WriteCount;
  }

private:
  std::string FileName;
  vtkPolyData* Input;
  int WriteCount;
};

#endif
