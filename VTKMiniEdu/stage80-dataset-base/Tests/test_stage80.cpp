#include "vtkDataSet.h"
#include "vtkPolyData.h"

#include <iostream>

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
  vtkPolyData polyData;
  int p0 = polyData.AddPoint(-1.0, 0.0, 2.0);
  int p1 = polyData.AddPoint(3.0, 4.0, -2.0);
  int p2 = polyData.AddPoint(0.5, 1.0, 5.0);
  polyData.AddTriangle(p0, p1, p2);

  vtkDataSet* dataSet = &polyData;
  vtkBoundingBox bounds = dataSet->GetBounds();

  int failed = 0;
  failed |= Expect(dataSet->IsA("vtkDataSet"), "vtkPolyData should be a vtkDataSet");
  failed |= Expect(dataSet->IsA("vtkDataObject"), "vtkDataSet should be a vtkDataObject");
  failed |= Expect(dataSet->GetDataObjectType() == VTK_POLY_DATA, "vtkDataSet view should preserve concrete data object type");
  failed |= Expect(dataSet->GetNumberOfPoints() == 3, "vtkDataSet should expose point count");
  failed |= Expect(dataSet->GetNumberOfCells() == 1, "vtkDataSet should expose cell count");
  failed |= Expect(bounds.IsValid(), "vtkDataSet should expose valid bounds");
  failed |= Expect(bounds.GetMin().x == -1.0, "vtkDataSet bounds should preserve minimum x");
  failed |= Expect(bounds.GetMax().z == 5.0, "vtkDataSet bounds should preserve maximum z");
  failed |= Expect(vtkDataSet::SafeDownCast(&polyData) == dataSet, "SafeDownCast should accept data sets");
  failed |= Expect(vtkDataSet::SafeDownCast(0) == 0, "SafeDownCast should accept null");

  return failed;
}
