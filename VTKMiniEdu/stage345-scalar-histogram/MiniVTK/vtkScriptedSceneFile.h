#pragma once

#include "vtkMiniConsoleCommands.h"
#include "vtkMiniViewer.h"

#include <fstream>
#include <string>

class vtkScriptedSceneFile
{
public:
  vtkScriptedSceneFile()
    : ExecutedCommandCount(0),
      FailedCommandCount(0)
  {
  }

  int GetExecutedCommandCount() const
  {
    return this->ExecutedCommandCount;
  }

  int GetFailedCommandCount() const
  {
    return this->FailedCommandCount;
  }

  bool Load(vtkMiniViewer* viewer, const char* fileName)
  {
    this->ExecutedCommandCount = 0;
    this->FailedCommandCount = 0;

    if (!viewer || !fileName)
    {
      return false;
    }

    std::ifstream file(fileName);
    if (!file)
    {
      return false;
    }

    vtkMiniConsoleCommands console;
    std::string line;
    while (std::getline(file, line))
    {
      const std::string trimmed = this->Trim(line);
      if (trimmed.empty() || trimmed[0] == '#')
      {
        continue;
      }

      if (console.Execute(viewer, trimmed.c_str()))
      {
        ++this->ExecutedCommandCount;
      }
      else
      {
        ++this->FailedCommandCount;
      }
    }

    return this->FailedCommandCount == 0;
  }

private:
  std::string Trim(const std::string& text) const
  {
    const std::string whitespace = " \t\r\n";
    const std::string::size_type begin = text.find_first_not_of(whitespace);
    if (begin == std::string::npos)
    {
      return "";
    }
    const std::string::size_type end = text.find_last_not_of(whitespace);
    return text.substr(begin, end - begin + 1);
  }

  int ExecutedCommandCount;
  int FailedCommandCount;
};
