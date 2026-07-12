#pragma once

#include <string>

class vtkPipelineOverview
{
public:
  std::string Describe() const
  {
    return
      "MiniVTK Pipeline Overview\n"
      "Algorithm: source and filter objects own pipeline work.\n"
      "Executive: schedules Update through request phases.\n"
      "Request: names one pipeline phase and carries Information.\n"
      "Information: stores request key/value data such as update extent.\n"
      "Mapper: consumes algorithm output and pulls upstream Update.\n";
  }
};
