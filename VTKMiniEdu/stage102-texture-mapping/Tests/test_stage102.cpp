#include "vtkFloatArray.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkTextureObject.h"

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

  vtkPolyData mesh;
  const int p0 = mesh.AddPoint(0.0, 0.0, 0.0);
  const int p1 = mesh.AddPoint(1.0, 0.0, 0.0);
  const int p2 = mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(p0, p1, p2);

  vtkFloatArray tcoords;
  tcoords.SetName("TextureCoordinates");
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
  failed |= Expect(texture->Create2DFromRGBA(2, 2, pixels), "texture upload should still work in stage102");

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.SetTexture(texture);
  mapper.BuildBufferObjects();
  mapper.BindVertexArray();

  failed |= Expect(mapper.GetTexture() == texture, "mapper should retain assigned texture object");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetNumberOfTuples() == 3, "triangle should expand three texture coordinate tuples");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetNumberOfComponents() == 2, "texture coordinate buffer should use two components");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetValue(0) == 0.0, "first texture u should be copied");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetValue(1) == 0.0, "first texture v should be copied");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetValue(2) == 1.0, "second texture u should be copied");
  failed |= Expect(mapper.GetTexCoordBuffer()->GetValue(3) == 0.0, "second texture v should be copied");
  failed |= Expect(mapper.GetVertexArrayObject()->HasAttribute("tcoordMC"), "VAO should expose texture coordinate attribute");
  failed |= Expect(mapper.GetShaderProgram()->HasUniform("textureEnabled"), "shader should expose texture enabled uniform");
  failed |= Expect(mapper.GetShaderProgram()->GetUniform("textureEnabled").x == 1.0, "texture enabled uniform should be true");

  mapper.SetTexture(0);
  mapper.BuildBufferObjects();
  mapper.BindVertexArray();
  failed |= Expect(mapper.GetTexCoordBuffer()->GetNumberOfTuples() == 0, "missing texture should release texture coordinate buffer");
  failed |= Expect(mapper.GetShaderProgram()->GetUniform("textureEnabled").x == 0.0, "texture enabled uniform should be false");

  texture->UnRegister();

  const char* argv[] = {
    "stage102_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage102 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage102 should retain debug flag");

  return failed;
}
