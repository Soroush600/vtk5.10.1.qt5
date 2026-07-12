#ifndef MINI_VTK_MINI_VTK_OVERVIEW_H
#define MINI_VTK_MINI_VTK_OVERVIEW_H

#include <string>

class vtkMiniVTKOverview
{
public:
  int GetStageNumber() const
  {
    return 100;
  }

  int GetTopicCount() const
  {
    return 4;
  }

  std::string GetTopicName(int index) const
  {
    switch (index)
    {
      case 0: return "rendering";
      case 1: return "data-model";
      case 2: return "pipeline";
      case 3: return "debug-application";
      default: return "";
    }
  }

  std::string BuildSummary() const
  {
    std::string text;
    text += "rendering: render window -> renderer -> prop -> mapper -> OpenGL\n";
    text += "data-model: polydata -> points/cells -> data arrays\n";
    text += "pipeline: algorithm -> executive -> request -> output port\n";
    text += "debug-application: logger -> timer -> graph dump -> scene/application\n";
    return text;
  }
};

#endif
