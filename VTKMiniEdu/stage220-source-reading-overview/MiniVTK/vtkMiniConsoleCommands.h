#pragma once

#include "vtkMiniViewer.h"
#include "vtkProperty.h"

#include <sstream>
#include <string>

class vtkMiniConsoleCommands
{
public:
  vtkMiniConsoleCommands()
    : LastCommand("")
  {
  }

  const char* GetLastCommand() const
  {
    return this->LastCommand.c_str();
  }

  bool Execute(vtkMiniViewer* viewer, const char* line)
  {
    if (!viewer || !line)
    {
      return false;
    }

    std::istringstream input(line);
    std::string command;
    input >> command;
    this->LastCommand = command;

    if (command == "color")
    {
      double r = 0.0;
      double g = 0.0;
      double b = 0.0;
      if (!(input >> r >> g >> b))
      {
        return false;
      }
      viewer->GetActor()->GetProperty()->SetColor(r, g, b);
      return true;
    }

    if (command == "line_width")
    {
      double value = 0.0;
      if (!(input >> value))
      {
        return false;
      }
      viewer->GetActor()->GetProperty()->SetLineWidth(value);
      return true;
    }

    if (command == "point_size")
    {
      double value = 0.0;
      if (!(input >> value))
      {
        return false;
      }
      viewer->GetActor()->GetProperty()->SetPointSize(value);
      return true;
    }

    if (command == "representation")
    {
      std::string value;
      input >> value;
      if (value == "surface")
      {
        viewer->GetActor()->GetProperty()->SetRepresentationToSurface();
        return true;
      }
      if (value == "wireframe")
      {
        viewer->GetActor()->GetProperty()->SetRepresentationToWireframe();
        return true;
      }
      if (value == "points")
      {
        viewer->GetActor()->GetProperty()->SetRepresentationToPoints();
        return true;
      }
      return false;
    }

    if (command == "camera_position")
    {
      double x = 0.0;
      double y = 0.0;
      double z = 0.0;
      if (!(input >> x >> y >> z))
      {
        return false;
      }
      viewer->GetRenderer()->GetActiveCamera()->SetPosition(x, y, z);
      return true;
    }

    if (command == "camera_parallel")
    {
      std::string value;
      input >> value;
      if (value == "on")
      {
        viewer->GetRenderer()->GetActiveCamera()->SetParallelProjection(true);
        return true;
      }
      if (value == "off")
      {
        viewer->GetRenderer()->GetActiveCamera()->SetParallelProjection(false);
        return true;
      }
      return false;
    }

    return false;
  }

private:
  std::string LastCommand;
};
