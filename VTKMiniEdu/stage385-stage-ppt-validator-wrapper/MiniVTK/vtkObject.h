#pragma once

#include "vtkCommand.h"
#include "vtkObjectBase.h"

#include <string>
#include <vector>

class vtkObject : public vtkObjectBase
{
public:
  static vtkObject* New()
  {
    return new vtkObject();
  }

  void Modified()
  {
    this->MTime = this->NextTime();
    this->InvokeEvent(1);
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  void SetDebugName(const char* name)
  {
    const std::string next = name ? name : "";
    if (this->DebugName != next)
    {
      this->DebugName = next;
      this->Modified();
    }
  }

  std::string GetDebugName() const
  {
    return this->DebugName;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkObject") ||
      this->vtkObjectBase::IsA(typeName);
  }

  void AddObserver(unsigned long eventId, vtkCommand* command)
  {
    if (!command)
    {
      return;
    }
    command->Register();
    ObserverEntry entry = { eventId, command };
    this->Observers.push_back(entry);
  }

  void InvokeEvent(unsigned long eventId, void* callData = 0)
  {
    for (std::size_t i = 0; i < this->Observers.size(); ++i)
    {
      if (this->Observers[i].EventId == eventId && this->Observers[i].Command)
      {
        this->Observers[i].Command->Execute(this, eventId, callData);
      }
    }
  }

protected:
  vtkObject() : MTime(this->NextTime()), DebugName() {}
  virtual ~vtkObject()
  {
    for (std::size_t i = 0; i < this->Observers.size(); ++i)
    {
      if (this->Observers[i].Command)
      {
        this->Observers[i].Command->UnRegister();
      }
    }
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 0;
    return ++globalTime;
  }

  std::string GetDebugNameForTrace() const
  {
    return this->DebugName.empty() ? std::string("vtkObject") : this->DebugName;
  }

private:
  struct ObserverEntry
  {
    unsigned long EventId;
    vtkCommand* Command;
  };

  unsigned long MTime;
  std::string DebugName;
  std::vector<ObserverEntry> Observers;
};
