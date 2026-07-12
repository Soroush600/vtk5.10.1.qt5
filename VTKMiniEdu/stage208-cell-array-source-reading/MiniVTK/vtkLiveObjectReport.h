#pragma once

#include "vtkObjectRegistry.h"

#include <sstream>
#include <string>

class vtkLiveObjectReport
{
public:
  vtkLiveObjectReport()
    : Registry(0)
  {
  }

  void SetRegistry(vtkObjectRegistry* registry)
  {
    this->Registry = registry;
  }

  vtkObjectRegistry* GetRegistry() const
  {
    return this->Registry;
  }

  int GetLiveObjectCount() const
  {
    return this->Registry ? this->Registry->GetNumberOfObjects() : 0;
  }

  bool HasLiveObjects() const
  {
    return this->GetLiveObjectCount() > 0;
  }

  std::string BuildReport() const
  {
    std::ostringstream report;
    const int count = this->GetLiveObjectCount();
    report << "Live objects: " << count;

    if (this->Registry && count > 0)
    {
      report << "\n" << this->Registry->BuildSummary();
      report << "\nWARNING: live objects remain";
    }
    else
    {
      report << "\nNo live objects.";
    }

    return report.str();
  }

private:
  vtkObjectRegistry* Registry;
};
