#include "vtkCamera.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"
#include "vtkShaderProgram.h"
#include "vtkUniformManager.h"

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
  int failed = 0;

  vtkShaderProgram shader;
  vtkUniformManager uniforms;
  vtkMatrix4x4 matrix;
  matrix.SetElement(0, 0, 2.0);
  matrix.SetElement(1, 1, 3.0);
  matrix.SetElement(2, 2, 4.0);

  uniforms.SetUniform3f("diffuseColor", 0.2, 0.4, 0.6);
  uniforms.SetUniform1f("textureEnabled", 1.0);
  uniforms.SetMatrix4x4("modelViewProjectionMatrix", matrix);
  failed |= Expect(uniforms.GetNumberOfUniforms() == 3, "uniform manager should count stored uniforms");
  failed |= Expect(uniforms.HasUniform("diffuseColor"), "uniform manager should find vec3 uniform");
  failed |= Expect(uniforms.HasUniform("textureEnabled"), "uniform manager should find scalar uniform");
  failed |= Expect(uniforms.HasUniform("modelViewProjectionMatrix"), "uniform manager should find matrix uniform");

  uniforms.ApplyToShader(&shader);
  failed |= Expect(shader.GetUniform("diffuseColor").x == 0.2, "manager should apply vec3 x");
  failed |= Expect(shader.GetUniform("diffuseColor").y == 0.4, "manager should apply vec3 y");
  failed |= Expect(shader.GetUniform("diffuseColor").z == 0.6, "manager should apply vec3 z");
  failed |= Expect(shader.GetUniform("textureEnabled").x == 1.0, "manager should apply scalar as vec3 x");
  failed |= Expect(shader.GetMatrixUniform("modelViewProjectionMatrix").GetElement(1, 1) == 3.0,
    "manager should apply matrix uniform");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkProperty property;
  property.SetColor(0.7, 0.3, 0.1);

  vtkCamera camera;
  camera.SetPosition(0.0, 0.0, 5.0);
  camera.SetFocalPoint(0.0, 0.0, 0.0);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.SetCamera(&camera);
  mapper.PrepareModernResources(&property);
  failed |= Expect(mapper.GetUniformManager()->HasUniform("diffuseColor"),
    "mapper should store diffuseColor in uniform manager");
  failed |= Expect(mapper.GetUniformManager()->HasUniform("modelViewProjectionMatrix"),
    "mapper should store camera matrix in uniform manager");
  failed |= Expect(mapper.GetShaderProgram()->GetUniform("diffuseColor").x == 0.7,
    "mapper uniform manager should apply property color to shader");
  failed |= Expect(mapper.GetShaderProgram()->HasMatrixUniform("modelViewProjectionMatrix"),
    "mapper uniform manager should apply camera matrix to shader");

  const char* argv[] = {
    "stage104_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage104 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage104 should retain debug flag");

  return failed;
}
