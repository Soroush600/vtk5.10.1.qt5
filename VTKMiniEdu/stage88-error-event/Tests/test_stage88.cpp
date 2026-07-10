#include "vtkCallbackCommand.h"
#include "vtkCommand.h"
#include "vtkPolyDataReader.h"

#include <iostream>
#include <string>
#include <vector>

struct EventLog
{
  std::vector<std::string> Errors;
};

static void OnError(vtkObject*, unsigned long eventId, void* clientData, void* callData)
{
  if (eventId != vtkCommand::ErrorEvent)
  {
    return;
  }
  EventLog* log = static_cast<EventLog*>(clientData);
  const char* message = static_cast<const char*>(callData);
  if (log && message)
  {
    log->Errors.push_back(message);
  }
}

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  vtkPolyDataReader reader;
  EventLog log;

  vtkCallbackCommand* command = vtkCallbackCommand::New();
  command->SetCallback(OnError);
  command->SetClientData(&log);
  reader.AddObserver(vtkCommand::ErrorEvent, command);
  command->Delete();

  reader.Update();

  int failed = 0;
  failed |= Expect(log.Errors.size() == 1, "empty filename should emit one error event");
  failed |= Expect(reader.HasError(), "reader should remember that an error occurred");
  failed |= Expect(std::string(reader.GetLastError()) == "FileName is empty", "reader should store empty filename error");
  if (!log.Errors.empty())
  {
    failed |= Expect(log.Errors[0] == "FileName is empty", "error event should carry the error message");
  }

  reader.SetFileName("__missing_stage88_file__.poly");
  reader.Update();

  failed |= Expect(log.Errors.size() == 2, "missing file should emit another error event");
  failed |= Expect(std::string(reader.GetLastError()) == "Could not open file: __missing_stage88_file__.poly", "reader should store missing file error");

  reader.ClearError();
  failed |= Expect(!reader.HasError(), "ClearError should clear error flag");
  failed |= Expect(std::string(reader.GetLastError()).empty(), "ClearError should clear message");

  return failed;
}
