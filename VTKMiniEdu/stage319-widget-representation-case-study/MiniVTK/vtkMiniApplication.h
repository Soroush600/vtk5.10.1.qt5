#pragma once

#include "vtkDebugLogger.h"
#include "vtkMiniViewer.h"
#include "vtkSceneDescription.h"

#include <cstdlib>
#include <string>

class vtkMiniApplication
{
public:
  vtkMiniApplication()
    : WindowWidth(900),
      WindowHeight(700),
      WindowTitle("MiniVTK Application"),
      InputFileName(),
      SceneFileName(),
      DebugEnabled(false)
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

  void SetSceneFileName(const char* fileName)
  {
    this->SceneFileName = fileName ? fileName : "";
    this->Logger.Log("Application", "Scene file configured");
  }

  std::string GetSceneFileName() const { return this->SceneFileName; }
  bool GetDebugEnabled() const { return this->DebugEnabled; }

  bool ParseCommandLine(int argc, char** argv)
  {
    for (int i = 1; i < argc; ++i)
    {
      const std::string option = argv[i] ? argv[i] : "";
      if (option == "--input")
      {
        if (i + 1 >= argc)
        {
          this->Logger.Log("Application", "Missing --input value");
          return false;
        }
        this->SetInputFileName(argv[++i]);
      }
      else if (option == "--scene")
      {
        if (i + 1 >= argc)
        {
          this->Logger.Log("Application", "Missing --scene value");
          return false;
        }
        this->SetSceneFileName(argv[++i]);
      }
      else if (option == "--size")
      {
        if (i + 1 >= argc || !this->ParseSize(argv[++i]))
        {
          this->Logger.Log("Application", "Invalid --size value");
          return false;
        }
      }
      else if (option == "--title")
      {
        if (i + 1 >= argc)
        {
          this->Logger.Log("Application", "Missing --title value");
          return false;
        }
        this->SetWindowTitle(argv[++i]);
      }
      else if (option == "--debug")
      {
        this->DebugEnabled = true;
        this->Logger.Log("Application", "Debug enabled");
      }
      else
      {
        this->Logger.Log("Application", "Unknown command line option");
        return false;
      }
    }
    return true;
  }

  bool ApplySceneFile()
  {
    if (this->SceneFileName.empty())
    {
      return false;
    }
    vtkSceneDescription scene;
    if (!scene.Load(this->SceneFileName.c_str()))
    {
      this->Logger.Log("Application", "Scene file load failed");
      return false;
    }
    scene.ApplyTo(this->Viewer.GetActor(), this->Viewer.GetRenderer()->GetActiveCamera());
    this->SetInputFileName(scene.GetDataFileName().c_str());
    this->Logger.Log("Application", "Scene file applied");
    return true;
  }

  bool Load()
  {
    if (!this->SceneFileName.empty())
    {
      this->ApplySceneFile();
    }
    if (this->InputFileName.empty())
    {
      this->Logger.Log("Application", "No input file configured");
      return false;
    }
    const bool ok = this->Viewer.LoadDataFile(this->InputFileName.c_str());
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
  bool ParseSize(const char* text)
  {
    const std::string value = text ? text : "";
    const std::string::size_type x = value.find('x');
    if (x == std::string::npos)
    {
      return false;
    }
    const int width = std::atoi(value.substr(0, x).c_str());
    const int height = std::atoi(value.substr(x + 1).c_str());
    if (width <= 0 || height <= 0)
    {
      return false;
    }
    this->SetWindowSize(width, height);
    return true;
  }

  vtkMiniViewer Viewer;
  vtkDebugLogger Logger;
  int WindowWidth;
  int WindowHeight;
  std::string WindowTitle;
  std::string InputFileName;
  std::string SceneFileName;
  bool DebugEnabled;
};
