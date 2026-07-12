#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkInteractionDebugTrace
{
public:
  vtkInteractionDebugTrace()
  {
  }

  void RecordMouseEvent(const char* name, int x, int y, const char* target)
  {
    Event event;
    event.Name = name ? name : "";
    event.X = x;
    event.Y = y;
    event.Key = 0;
    event.Target = target ? target : "";
    this->Events.push_back(event);
  }

  void RecordKeyEvent(const char* name, char key, const char* target)
  {
    Event event;
    event.Name = name ? name : "";
    event.X = 0;
    event.Y = 0;
    event.Key = key;
    event.Target = target ? target : "";
    this->Events.push_back(event);
  }

  int GetNumberOfEvents() const
  {
    return static_cast<int>(this->Events.size());
  }

  const char* GetEventName(int index) const
  {
    const Event* event = this->GetEvent(index);
    return event ? event->Name.c_str() : "";
  }

  int GetEventX(int index) const
  {
    const Event* event = this->GetEvent(index);
    return event ? event->X : 0;
  }

  int GetEventY(int index) const
  {
    const Event* event = this->GetEvent(index);
    return event ? event->Y : 0;
  }

  char GetEventKey(int index) const
  {
    const Event* event = this->GetEvent(index);
    return event ? event->Key : 0;
  }

  const char* GetEventTarget(int index) const
  {
    const Event* event = this->GetEvent(index);
    return event ? event->Target.c_str() : "";
  }

  std::string BuildSummary() const
  {
    std::ostringstream summary;
    for (std::size_t i = 0; i < this->Events.size(); ++i)
    {
      const Event& event = this->Events[i];
      if (i > 0)
      {
        summary << "\n";
      }
      summary << event.Name << " " << event.Target;
      if (event.Key)
      {
        summary << " key=" << event.Key;
      }
      else
      {
        summary << " (" << event.X << "," << event.Y << ")";
      }
    }
    return summary.str();
  }

  void Clear()
  {
    this->Events.clear();
  }

private:
  struct Event
  {
    std::string Name;
    int X;
    int Y;
    char Key;
    std::string Target;
  };

  const Event* GetEvent(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Events.size()))
    {
      return 0;
    }
    return &this->Events[static_cast<std::size_t>(index)];
  }

  std::vector<Event> Events;
};
