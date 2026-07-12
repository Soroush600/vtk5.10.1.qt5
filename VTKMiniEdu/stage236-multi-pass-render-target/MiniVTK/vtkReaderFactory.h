#ifndef MINI_VTK_READER_FACTORY_H
#define MINI_VTK_READER_FACTORY_H

#include "vtkOBJReader.h"
#include "vtkPolyDataAlgorithm.h"
#include "vtkPolyDataReader.h"
#include "vtkSTLReader.h"

#include <algorithm>
#include <cctype>
#include <string>

class vtkReaderFactory
{
public:
  static vtkPolyDataAlgorithm* CreateReader(const char* fileName)
  {
    const std::string extension = vtkReaderFactory::GetLowerExtension(fileName);
    if (extension == ".poly" || extension == ".vtk")
    {
      return vtkPolyDataReader::New();
    }
    if (extension == ".stl")
    {
      return vtkSTLReader::New();
    }
    if (extension == ".obj")
    {
      return vtkOBJReader::New();
    }
    return 0;
  }

private:
  static std::string GetLowerExtension(const char* fileName)
  {
    if (!fileName)
    {
      return std::string();
    }

    const std::string name(fileName);
    const std::string::size_type dot = name.find_last_of('.');
    if (dot == std::string::npos || dot + 1 >= name.size())
    {
      return std::string();
    }

    std::string extension = name.substr(dot);
    std::transform(extension.begin(), extension.end(), extension.begin(), vtkReaderFactory::ToLower);
    return extension;
  }

  static char ToLower(char value)
  {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(value)));
  }
};

#endif
