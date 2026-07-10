#ifndef MINI_VTK_TYPED_ARRAY_DISPATCHER_H
#define MINI_VTK_TYPED_ARRAY_DISPATCHER_H

#include "vtkDataArray.h"
#include "vtkDoubleArray.h"
#include "vtkFloatArray.h"
#include "vtkIntArray.h"
#include "vtkUnsignedCharArray.h"

class vtkTypedArrayDispatcher
{
public:
  template <typename TWorker>
  bool Dispatch(vtkDataArray* array, TWorker& worker) const
  {
    if (!array)
    {
      return false;
    }

    if (vtkFloatArray* typed = dynamic_cast<vtkFloatArray*>(array))
    {
      worker(typed, "float");
      return true;
    }
    if (vtkDoubleArray* typed = dynamic_cast<vtkDoubleArray*>(array))
    {
      worker(typed, "double");
      return true;
    }
    if (vtkIntArray* typed = dynamic_cast<vtkIntArray*>(array))
    {
      worker(typed, "int");
      return true;
    }
    if (vtkUnsignedCharArray* typed = dynamic_cast<vtkUnsignedCharArray*>(array))
    {
      worker(typed, "unsigned char");
      return true;
    }

    return false;
  }
};

#endif
