#include "vtkCamera.h"
#include "vtkMatrix4x4.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"

#include <cmath>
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

bool nearEnough(double a, double b)
{
  return std::fabs(a - b) < 1e-6;
}
}

int main()
{
  vtkCamera camera;
  camera.SetPosition(0.0, -5.0, 0.0);
  camera.SetFocalPoint(0.0, 0.0, 0.0);
  camera.SetViewUp(0.0, 0.0, 1.0);
  camera.SetViewAngle(90.0);
  camera.SetClippingRange(1.0, 11.0);

  vtkMatrix4x4 view = camera.GetViewMatrix();
  vtkVec3 eyeInView = view.MultiplyPoint(camera.GetPosition());
  vtkVec3 focalInView = view.MultiplyPoint(camera.GetFocalPoint());
  expect(nearEnough(eyeInView.x, 0.0), "eye view x should be origin");
  expect(nearEnough(eyeInView.y, 0.0), "eye view y should be origin");
  expect(nearEnough(eyeInView.z, 0.0), "eye view z should be origin");
  expect(nearEnough(focalInView.z, -5.0), "focal point should be in front of camera");

  vtkMatrix4x4 projection = camera.GetProjectionMatrix(1.0);
  expect(nearEnough(projection.GetElement(0, 0), 1.0), "90 degree perspective x scale should be 1");
  expect(nearEnough(projection.GetElement(1, 1), 1.0), "90 degree perspective y scale should be 1");
  expect(projection.GetElement(3, 2) < 0.0, "perspective matrix should have perspective divide term");

  vtkMatrix4x4 composite = camera.GetCompositeProjectionMatrix(1.0);
  vtkVec3 projectedFocal = composite.MultiplyPoint(camera.GetFocalPoint());
  expect(projectedFocal.z > -1.0 && projectedFocal.z < 1.0,
    "focal point should project inside clip depth range");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.SetCamera(&camera);
  mapper.Render(0);

  expect(mapper.GetShaderProgram()->HasMatrixUniform("modelViewProjectionMatrix"),
    "mapper should pass camera composite matrix to shader");
  expect(nearEnough(mapper.GetShaderProgram()->GetMatrixUniform("modelViewProjectionMatrix").GetElement(3, 2),
    composite.GetElement(3, 2)), "matrix uniform should match camera composite matrix");

  return 0;
}
