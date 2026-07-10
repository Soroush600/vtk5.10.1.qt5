#include "vtkCamera.h"
#include "vtkCameraBookmark.h"

#include <cmath>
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

static bool NearlyEqual(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
}

static bool SameVec3(const vtkVec3& a, const vtkVec3& b)
{
  return NearlyEqual(a.x, b.x) && NearlyEqual(a.y, b.y) && NearlyEqual(a.z, b.z);
}

int main()
{
  vtkCamera camera;
  camera.SetPosition(1.0, 2.0, 3.0);
  camera.SetFocalPoint(0.5, 0.25, -1.0);
  camera.SetViewUp(0.0, 1.0, 0.0);
  camera.SetViewAngle(42.0);
  camera.SetParallelProjection(true);
  camera.SetParallelScale(5.0);
  camera.SetClippingRange(0.2, 250.0);

  vtkCameraBookmark bookmark;
  bookmark.SaveFrom(&camera);

  camera.SetPosition(9.0, 8.0, 7.0);
  camera.SetFocalPoint(6.0, 5.0, 4.0);
  camera.SetViewUp(1.0, 0.0, 0.0);
  camera.SetViewAngle(20.0);
  camera.SetParallelProjection(false);
  camera.SetParallelScale(2.0);
  camera.SetClippingRange(1.0, 10.0);

  bookmark.RestoreTo(&camera);

  double nearPlane = 0.0;
  double farPlane = 0.0;
  camera.GetClippingRange(nearPlane, farPlane);

  int failed = 0;
  failed |= Expect(SameVec3(camera.GetPosition(), vtkMakeVec3(1.0, 2.0, 3.0)), "bookmark should restore position");
  failed |= Expect(SameVec3(camera.GetFocalPoint(), vtkMakeVec3(0.5, 0.25, -1.0)), "bookmark should restore focal point");
  failed |= Expect(SameVec3(camera.GetViewUp(), vtkMakeVec3(0.0, 1.0, 0.0)), "bookmark should restore view up");
  failed |= Expect(NearlyEqual(camera.GetViewAngle(), 42.0), "bookmark should restore view angle");
  failed |= Expect(camera.GetParallelProjection(), "bookmark should restore parallel projection flag");
  failed |= Expect(NearlyEqual(camera.GetParallelScale(), 5.0), "bookmark should restore parallel scale");
  failed |= Expect(NearlyEqual(nearPlane, 0.2), "bookmark should restore near clipping plane");
  failed |= Expect(NearlyEqual(farPlane, 250.0), "bookmark should restore far clipping plane");

  return failed;
}
