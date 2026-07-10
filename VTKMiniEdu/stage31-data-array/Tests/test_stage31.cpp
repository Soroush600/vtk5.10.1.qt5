#include "vtkFloatArray.h"

#include <cmath>
#include <iostream>
#include <string>

namespace
{
bool AlmostEqual(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}

int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkFloatArray scalars;
  scalars.SetName("temperature");
  scalars.SetNumberOfComponents(3);
  scalars.InsertNextTuple3(1.0, 2.0, 3.0);
  scalars.InsertNextTuple3(4.0, 5.0, 6.0);

  if (std::string(scalars.GetName()) != "temperature")
  {
    return Fail("array name was not stored");
  }

  if (scalars.GetNumberOfComponents() != 3)
  {
    return Fail("component count was not stored");
  }

  if (scalars.GetNumberOfTuples() != 2)
  {
    return Fail("tuple count should be value count divided by components");
  }

  if (!AlmostEqual(scalars.GetComponent(0, 0), 1.0) ||
      !AlmostEqual(scalars.GetComponent(0, 2), 3.0) ||
      !AlmostEqual(scalars.GetComponent(1, 1), 5.0))
  {
    return Fail("tuple components were not stored in tuple/component order");
  }

  scalars.SetComponent(1, 2, 9.0);
  if (!AlmostEqual(scalars.GetComponent(1, 2), 9.0))
  {
    return Fail("SetComponent did not update the selected tuple component");
  }

  vtkFloatArray oneComponent;
  oneComponent.SetName("pressure");
  oneComponent.InsertNextValue(10.0);
  oneComponent.InsertNextValue(20.0);

  if (oneComponent.GetNumberOfComponents() != 1 ||
      oneComponent.GetNumberOfTuples() != 2 ||
      !AlmostEqual(oneComponent.GetValue(1), 20.0))
  {
    return Fail("single component array behavior is incorrect");
  }

  return 0;
}
