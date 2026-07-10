#include "vtkFloatArray.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkShaderProgram.h"
#include "vtkTextureObject.h"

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

static bool Contains(const std::string& text, const char* pattern)
{
  return text.find(pattern) != std::string::npos;
}

int main()
{
  int failed = 0;

  vtkShaderProgram shader;
  shader.SetVertexShaderSource(
    "void main()\n"
    "{\n"
    "  //VTK::Position::Impl\n"
    "}\n");
  shader.SetFragmentShaderSource(
    "void main()\n"
    "{\n"
    "  //VTK::Color::Impl\n"
    "}\n");
  shader.AddShaderReplacement(vtkShaderProgram::Vertex, "//VTK::Position::Impl",
    "gl_Position = vec4(1.0);", false);
  shader.AddShaderReplacement(vtkShaderProgram::Fragment, "//VTK::Color::Impl",
    "gl_FragColor = vec4(0.25, 0.5, 0.75, 1.0);", true);
  failed |= Expect(shader.GetNumberOfShaderReplacements() == 2, "shader should store replacement records");
  failed |= Expect(shader.CompileAndLink(), "shader with replacements should compile in teaching model");
  failed |= Expect(Contains(shader.GetCompiledVertexShaderSource(), "gl_Position = vec4(1.0);"),
    "vertex shader should include replacement code");
  failed |= Expect(Contains(shader.GetCompiledVertexShaderSource(), "//VTK::Position::Impl"),
    "replace-first mode should keep original marker");
  failed |= Expect(Contains(shader.GetCompiledFragmentShaderSource(), "gl_FragColor = vec4(0.25, 0.5, 0.75, 1.0);"),
    "fragment shader should include replacement code");
  failed |= Expect(!Contains(shader.GetCompiledFragmentShaderSource(), "//VTK::Color::Impl"),
    "replace-all mode should remove original marker");

  vtkPolyData mesh;
  const int p0 = mesh.AddPoint(0.0, 0.0, 0.0);
  const int p1 = mesh.AddPoint(1.0, 0.0, 0.0);
  const int p2 = mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(p0, p1, p2);

  vtkFloatArray tcoords;
  tcoords.SetNumberOfComponents(2);
  tcoords.InsertNextTuple2(0.0, 0.0);
  tcoords.InsertNextTuple2(1.0, 0.0);
  tcoords.InsertNextTuple2(0.0, 1.0);
  mesh.GetPointData()->SetTCoords(&tcoords);

  vtkTextureObject* texture = vtkTextureObject::New();
  const unsigned char pixels[] = {
    255, 0, 0, 255,
    0, 255, 0, 255,
    0, 0, 255, 255,
    255, 255, 255, 255
  };
  texture->Create2DFromRGBA(2, 2, pixels);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.SetTexture(texture);
  mapper.AddFragmentShaderReplacement("//VTK::Color::Impl",
    "gl_FragColor = vec4(0.1, 0.2, 0.3, 1.0);",
    true);
  mapper.BindVertexArray();
  failed |= Expect(mapper.GetShaderProgram()->GetNumberOfShaderReplacements() == 1,
    "mapper should forward fragment shader replacement into shader program");
  failed |= Expect(Contains(mapper.GetShaderProgram()->GetCompiledFragmentShaderSource(), "vec4(0.1, 0.2, 0.3, 1.0)"),
    "mapper compiled fragment shader should include replacement code");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetNumberOfTuples() == 3,
    "stage103 should retain texture coordinate expansion");

  texture->UnRegister();

  const char* argv[] = {
    "stage103_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage103 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage103 should retain debug flag");

  return failed;
}
