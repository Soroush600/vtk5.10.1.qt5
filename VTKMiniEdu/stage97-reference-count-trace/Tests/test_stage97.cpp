#include "vtkDebugLogger.h"
#include "vtkObject.h"

#include <iostream>
#include <string>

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
  vtkObject* object = vtkObject::New();
  vtkDebugLogger logger;

  int failed = 0;
  failed |= Expect(object->GetReferenceCount() == 1, "new object should start with reference count 1");
  failed |= Expect(object->GetReferenceCountLogger() == 0, "object should start without reference count logger");

  object->SetDebugName("tracked-object");
  object->SetReferenceCountLogger(&logger);
  failed |= Expect(object->GetReferenceCountLogger() == &logger, "object should store reference count logger");

  object->Register();
  failed |= Expect(object->GetReferenceCount() == 2, "Register should increment reference count");
  object->UnRegister();
  failed |= Expect(object->GetReferenceCount() == 1, "UnRegister should decrement reference count");

  failed |= Expect(logger.GetNumberOfEntries("refcount") == 2, "logger should receive register and unregister trace");
  failed |= Expect(logger.GetEntry(0).Message == "tracked-object Register count=2", "Register trace should include object name and count");
  failed |= Expect(logger.GetEntry(1).Message == "tracked-object UnRegister count=1", "UnRegister trace should include object name and count");

  object->SetReferenceCountLogger(0);
  object->Register();
  object->UnRegister();
  failed |= Expect(logger.GetNumberOfEntries("refcount") == 2, "disabled logger should not receive more entries");

  object->Delete();
  return failed;
}
