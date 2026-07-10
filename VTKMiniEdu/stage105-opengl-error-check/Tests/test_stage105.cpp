#include "vtkDebugLogger.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLErrorChecker.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProperty.h"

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

  vtkDebugLogger logger;
  vtkOpenGLErrorChecker checker;
  checker.SetLogger(&logger);
  failed |= Expect(!checker.HasError(), "new checker should have no error");
  failed |= Expect(checker.GetLastErrorCode() == vtkOpenGLErrorChecker::NoError,
    "new checker should report NoError");

  checker.RecordError(vtkOpenGLErrorChecker::InvalidOperation, "BindVertexArray");
  failed |= Expect(checker.HasError(), "recorded error should set error flag");
  failed |= Expect(checker.GetLastErrorCode() == vtkOpenGLErrorChecker::InvalidOperation,
    "checker should remember last error code");
  failed |= Expect(checker.GetLastOperation() == std::string("BindVertexArray"),
    "checker should remember last operation");
  failed |= Expect(Contains(checker.GetLastErrorMessage(), "GL_INVALID_OPERATION"),
    "checker should format OpenGL error name");
  failed |= Expect(logger.GetNumberOfEntries() == 1, "checker should log recorded error");
  failed |= Expect(Contains(logger.GetEntry(0).Message, "BindVertexArray"),
    "logged message should include operation name");

  checker.Clear();
  failed |= Expect(!checker.HasError(), "clear should reset error flag");
  failed |= Expect(checker.GetLastErrorCode() == vtkOpenGLErrorChecker::NoError,
    "clear should reset error code");

  vtkPolyData mesh;
  mesh.AddPoint(0.0, 0.0, 0.0);
  mesh.AddPoint(1.0, 0.0, 0.0);
  mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(0, 1, 2);

  vtkProperty property;
  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&mesh);
  mapper.GetOpenGLErrorChecker()->SetLogger(&logger);
  mapper.PrepareModernResources(&property);
  failed |= Expect(mapper.GetOpenGLErrorChecker()->GetCheckCount() >= 2,
    "mapper should check OpenGL error around resource preparation");
  failed |= Expect(!mapper.GetOpenGLErrorChecker()->HasError(),
    "normal teaching resource preparation should not record error");

  mapper.GetOpenGLErrorChecker()->RecordError(vtkOpenGLErrorChecker::InvalidEnum, "ManualTest");
  failed |= Expect(mapper.GetOpenGLErrorChecker()->HasError(),
    "mapper checker should expose manually recorded backend errors");

  const char* argv[] = {
    "stage105_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage105 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage105 should retain debug flag");

  return failed;
}
