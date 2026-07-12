#pragma once

#include "vtkInformation.h"

#include <sstream>
#include <string>

class vtkInformationDebugDump
{
public:
  std::string Dump(const vtkInformation* information) const
  {
    std::ostringstream stream;
    if (!information)
    {
      stream << "vtkInformation: null\n";
      return stream.str();
    }

    stream << "vtkInformation\n";
    if (information->Has("request-name"))
    {
      stream << "request-name = " << information->GetString("request-name") << "\n";
    }
    if (information->Has("update-extent"))
    {
      int extent[6] = { 0, 0, 0, 0, 0, 0 };
      const int defaults[6] = { 0, 0, 0, 0, 0, 0 };
      information->GetExtent("update-extent", extent, defaults);
      stream << "update-extent = ["
             << extent[0] << ", " << extent[1] << ", "
             << extent[2] << ", " << extent[3] << ", "
             << extent[4] << ", " << extent[5] << "]\n";
    }

    return stream.str();
  }
};
