#pragma once

#include "vtkDebugLogger.h"
#include "vtkMiniViewer.h"

#include <string>

class vtkMiniApplication
{
public:
  vtkMiniApplication()
    : WindowWidth(900),
      WindowHeight(700),
      WindowTitle("MiniVTK Application"),
      InputFileName()
  {
    this->Logger.Log("Application", "Application constructed");
  }

  void SetWindowSize(int width, int height)
  {
    this->WindowWidth = width > 0 ? width : 1;
    this->WindowHeight = height > 0 ? height : 1;
    this->Logger.Log("Application", "Window size configured");
  }

  int GetWindowWidth() const { return this->WindowWidth; }
  int GetWindowHeight() const { return this->WindowHeight; }

  void SetWindowTitle(const char* title)
  {
    this->WindowTitle = title ? title : "";
    this->Logger.Log("Application", "Window title configured");
  }

  std::string GetWindowTitle() const { return this->WindowTitle; }

  void SetInputFileName(const char* fileName)
  {
    this->InputFileName = fileName ? fileName : "";
    this->Logger.Log("Application", "Input file configured");
  }

  std::string GetInputFileName() const { return this->InputFileName; }

  bool Load()
  {
    if (this->InputFileName.empty())
    {
      this->Logger.Log("Application", "No input file configured");
      return false;
    }
    const bool ok = this->Viewer.LoadPolyDataFile(this->InputFileName.c_str());
    this->Logger.Log("Application", ok ? "Input file loaded" : "Input file load failed");
    return ok;
  }

  bool Create()
  {
    this->Logger.Log("Application", "Create window");
    return this->Viewer.Create(this->WindowWidth, this->WindowHeight, this->WindowTitle.c_str());
  }

  int Run()
  {
    this->Logger.Log("Application", "Run");
    this->Viewer.Render();
    return this->Viewer.Start();
  }

  vtkMiniViewer* GetViewer() { return &this->Viewer; }
  vtkDebugLogger* GetLogger() { return &this->Logger; }

private:
  vtkMiniViewer Viewer;
  vtkDebugLogger Logger;
  int WindowWidth;
  int WindowHeight;
  std::string WindowTitle;
  std::string InputFileName;
};
