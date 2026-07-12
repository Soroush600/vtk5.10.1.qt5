#include "vtkPickerSourceReading.h"

#include <iostream>

int main()
{
  vtkPickerSourceReading guide;
  std::cout << "MiniVTK Stage 216 - Picker Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkPicker") ? 0 : 1;
}