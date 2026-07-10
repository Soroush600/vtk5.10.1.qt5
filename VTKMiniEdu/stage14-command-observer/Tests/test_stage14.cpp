#include "vtkCallbackCommand.h"
#include "vtkCommand.h"
#include "vtkObject.h"
#include "vtkRenderWindow.h"
#include "vtkWin32OpenGLRenderWindow.h"

#include <cstdlib>
#include <iostream>

namespace
{
void expect(bool value, const char* message)
{
  if (!value)
  {
    std::cerr << message << std::endl;
    std::exit(1);
  }
}

void CountCallback(vtkObject* caller, unsigned long eventId, void* clientData)
{
  (void)caller;
  (void)eventId;
  int* count = static_cast<int*>(clientData);
  ++(*count);
}
}

int main()
{
  int modifiedCount = 0;
  vtkObject* object = vtkObject::New();
  vtkCallbackCommand* modifiedCommand = vtkCallbackCommand::New();
  modifiedCommand->SetCallback(CountCallback);
  modifiedCommand->SetClientData(&modifiedCount);
  object->AddObserver(vtkCommand::ModifiedEvent, modifiedCommand);

  object->Modified();
  expect(modifiedCount == 1, "Modified should invoke ModifiedEvent observer");

  modifiedCommand->Delete();
  object->Delete();

  int renderCount = 0;
  vtkRenderWindow* window = vtkRenderWindow::New();
  vtkCallbackCommand* renderCommand = vtkCallbackCommand::New();
  renderCommand->SetCallback(CountCallback);
  renderCommand->SetClientData(&renderCount);
  window->AddObserver(vtkCommand::RenderEvent, renderCommand);
  window->InvokeEvent(vtkCommand::RenderEvent);
  expect(renderCount == 1, "RenderEvent should invoke observer");

  renderCommand->Delete();
  window->Delete();
  return 0;
}
