#pragma once

#include "vtkExecutive.h"

#include <sstream>
#include <string>

class vtkExecutiveDebugGraph
{
public:
  std::string Dump(const vtkExecutive* executive) const
  {
    std::ostringstream stream;
    if (!executive)
    {
      stream << "ExecutiveDebugGraph: null\n";
      return stream.str();
    }

    stream << "ExecutiveDebugGraph\n";
    stream << "nodes:\n";
    for (int i = 0; i < executive->GetNumberOfRequests(); ++i)
    {
      stream << "  " << executive->GetRequestName(i) << "\n";
    }

    stream << "edges:\n";
    for (int i = 1; i < executive->GetNumberOfRequests(); ++i)
    {
      stream << "  " << executive->GetRequestName(i - 1)
             << " -> " << executive->GetRequestName(i) << "\n";
    }

    return stream.str();
  }
};
