#include "vtkAreaPicker.h"
#include "vtkBoxWidget.h"
#include "vtkHardwareSelector.h"
#include "vtkHardwarePickResult.h"
#include "vtkDepthPeelingPass.h"
#include "vtkGPUResourceManager.h"
#include "vtkFieldData.h"
#include "vtkHandleWidget.h"
#include "vtkCellLocator.h"
#include "vtkGenericCell.h"
#include "vtkHexahedron.h"
#include "vtkImageColorMapper.h"
#include "vtkDataObject.h"
#include "vtkDataSetCopySummary.h"
#include "vtkDataSetOverview.h"
#include "vtkDoubleArray.h"
#include "vtkImageData.h"
#include "vtkImageSliceMapper.h"
#include "vtkInformation.h"
#include "vtkInformationDebugDump.h"
#include "vtkInformationDoubleVectorKey.h"
#include "vtkInformationIntegerKey.h"
#include "vtkInformationKey.h"
#include "vtkInformationStringKey.h"
#include "vtkInteractionDebugTrace.h"
#include "vtkInteractionOverview.h"
#include "vtkModuleLayoutNotes.h"
#include "vtkClassHierarchyDumper.h"
#include "vtkObjectRegistry.h"
#include "vtkLiveObjectReport.h"
#include "vtkRenderResourceReport.h"
#include "vtkPipelineInspector.h"
#include "vtkSceneInspector.h"
#include "vtkPropertyEditorLite.h"
#include "vtkCameraControlPanelLite.h"
#include "vtkMiniConsoleCommands.h"
#include "vtkScriptedSceneFile.h"
#include "vtkRegressionImageTestLite.h"
#include "vtkGoldenDataTest.h"
#include "vtkPerformanceCounter.h"
#include "vtkSourceMap.h"
#include "vtkOpenGLSourceReadingGuide.h"
#include "vtkPipelineSourceReadingGuide.h"
#include "vtkObjectModelReadingGuide.h"
#include "vtkMiniVTKArchitectureBook.h"
#include "vtkMiniVTKFinalOverview.h"
#include "vtkAppendPolyData.h"
#include "vtkCleanPolyData.h"
#include "vtkClipPlaneWidgetConnector.h"
#include "vtkErrorForwarder.h"
#include "vtkExecutiveDebugGraph.h"
#include "vtkFloatArray.h"
#include "vtkIntArray.h"
#include "vtkMiniApplication.h"
#include "vtkOpenGLFramebufferObject.h"
#include "vtkOpenGLBackendSummary.h"
#include "vtkOpenGLDebugViewer.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkOpenGLState.h"
#include "vtkOpenGLVertexArrayObject.h"
#include "vtkPassThroughFilter.h"
#include "vtkPolyData.h"
#include "vtkPointLocator.h"
#include "vtkPointData.h"
#include "vtkPipelineCacheInspector.h"
#include "vtkPipelineCaseStudy.h"
#include "vtkPipelineOverview.h"
#include "vtkPipelineProfiler.h"
#include "vtkPlaneWidget.h"
#include "vtkProgressForwarder.h"
#include "vtkRectilinearGrid.h"
#include "vtkRenderPassCollection.h"
#include "vtkRenderer.h"
#include "vtkScalarBarActor.h"
#include "vtkInteractorStyleRubberBandPick.h"
#include "vtkInteractorStyleTrackballActor.h"
#include "vtkInteractorStyleSwitch.h"
#include "vtkWidgetRepresentation.h"
#include "vtkSelectionFrustum.h"
#include "vtkSelection.h"
#include "vtkSelectionNode.h"
#include "vtkShaderCache.h"
#include "vtkStreamingExtentSource.h"
#include "vtkStreamingImageSource.h"
#include "vtkStructuredGrid.h"
#include "vtkTetra.h"
#include "vtkCornerAnnotation.h"
#include "vtkCameraOrientationWidget.h"
#include "vtkMeasurementWidget.h"
#include "vtkTextActor.h"
#include "vtkTextureObject.h"
#include "vtkTranslucentPass.h"
#include "vtkTypedArrayDispatcher.h"
#include "vtkTwoInputPolyDataFilter.h"
#include "vtkUnsignedCharArray.h"
#include "vtkUnstructuredGrid.h"

#include <fstream>
#include <iostream>
#include <vector>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

struct vtkArrayDispatchProbe
{
  vtkArrayDispatchProbe()
    : TypeName("")
    , NumberOfTuples(0)
    , FirstComponent(0.0)
  {
  }

  template <typename TArray>
  void operator()(TArray* array, const char* typeName)
  {
    this->TypeName = typeName ? typeName : "";
    this->NumberOfTuples = array->GetNumberOfTuples();
    this->FirstComponent = array->GetComponent(0, 0);
  }

  std::string TypeName;
  int NumberOfTuples;
  double FirstComponent;
};

class vtkRequestProbeAlgorithm : public vtkPolyDataAlgorithm
{
public:
  vtkRequestProbeAlgorithm()
    : InformationCount(0)
    , UpdateExtentCount(0)
    , DataCount(0)
  {
  }

  int InformationCount;
  int UpdateExtentCount;
  int DataCount;

protected:
  void RequestInformation()
  {
    ++this->InformationCount;
  }

  void RequestUpdateExtent()
  {
    ++this->UpdateExtentCount;
  }

  void RequestData()
  {
    ++this->DataCount;
    this->Output.AddPoint(0.0, 0.0, 0.0);
  }
};

class vtkAbortProbeAlgorithm : public vtkPolyDataAlgorithm
{
public:
  vtkAbortProbeAlgorithm()
    : Iterations(0)
  {
  }

  int Iterations;

protected:
  void RequestData()
  {
    this->ClearAbortExecute();
    for (int i = 0; i < 10; ++i)
    {
      if (this->GetAbortExecute())
      {
        return;
      }
      ++this->Iterations;
      this->Output.AddPoint(static_cast<double>(i), 0.0, 0.0);
      if (i == 2)
      {
        this->SetAbortExecute(true);
      }
    }
  }
};

class vtkProgressCollectCommand : public vtkCommand
{
public:
  vtkProgressCollectCommand()
    : Count(0)
    , LastProgress(0.0)
  {
  }

  void Execute(vtkObject*, unsigned long eventId, void* callData)
  {
    if (eventId == vtkCommand::ProgressEvent && callData)
    {
      ++this->Count;
      this->LastProgress = *static_cast<double*>(callData);
    }
  }

  int Count;
  double LastProgress;
};

class vtkErrorCollectCommand : public vtkCommand
{
public:
  vtkErrorCollectCommand()
    : Count(0)
    , LastMessage("")
  {
  }

  void Execute(vtkObject*, unsigned long eventId, void* callData)
  {
    if (eventId == vtkCommand::ErrorEvent && callData)
    {
      ++this->Count;
      this->LastMessage = static_cast<const char*>(callData);
    }
  }

  int Count;
  std::string LastMessage;
};

int main()
{
  int failed = 0;

  vtkHardwareSelector selector;
  failed |= Expect(!selector.IsAllocated(), "new selector should not be allocated");
  failed |= Expect(selector.GetSelectedId() == 0, "new selector selected id should be zero");

  failed |= Expect(selector.SetArea(0, 0, 4, 3), "valid selector area should be accepted");
  failed |= Expect(selector.GetWidth() == 4, "selector width should be stored");
  failed |= Expect(selector.GetHeight() == 3, "selector height should be stored");
  failed |= Expect(selector.PrepareSelectionBuffer(), "selector should allocate offscreen selection target");
  failed |= Expect(selector.IsAllocated(), "selector should report allocated target");

  failed |= Expect(selector.RenderId(66051), "selector should render encoded id");
  failed |= Expect(selector.SelectPixel(0, 0), "selector should select a valid pixel");
  failed |= Expect(selector.GetSelectedId() == 66051, "selector should decode selected id");
  failed |= Expect(selector.GetSelectedX() == 0, "selector should remember selected x");
  failed |= Expect(selector.GetSelectedY() == 0, "selector should remember selected y");
  failed |= Expect(selector.GetSelectionImage()->GetWidth() == 4, "selector should expose selection image");
  failed |= Expect(selector.GetSelectionImage()->GetComponents() == 4, "selection image should be RGBA");

  failed |= Expect(!selector.SelectPixel(-1, 0), "negative x should be rejected");
  failed |= Expect(!selector.SelectPixel(4, 0), "x outside selection area should be rejected");
  failed |= Expect(selector.GetSelectedId() == 0, "failed selection should clear selected id");

  selector.ReleaseGraphicsResources();
  failed |= Expect(!selector.IsAllocated(), "release should clear selector target");
  failed |= Expect(selector.GetSelectionImage()->GetNumberOfBytes() == 0, "release should clear selection image");

  vtkHardwareSelector invalid;
  failed |= Expect(!invalid.SetArea(0, 0, 0, 3), "zero width selector area should be rejected");
  failed |= Expect(!invalid.PrepareSelectionBuffer(), "selector without area should not allocate");
  failed |= Expect(!invalid.RenderId(1), "unallocated selector should not render id");
  failed |= Expect(!invalid.SelectPixel(0, 0), "unallocated selector should not select pixel");

  const char* argv[] = {
    "stage133_tests",
    "--input", "viewer.poly",
    "--debug"
  };
  vtkMiniApplication app;
  failed |= Expect(app.ParseCommandLine(4, const_cast<char**>(argv)), "stage123 should retain command line parsing");
  failed |= Expect(app.GetDebugEnabled(), "stage123 should retain debug flag");

  vtkOpenGLState state;
  failed |= Expect(!state.GetBlendEnabled(), "new OpenGL state should start with blend disabled");
  failed |= Expect(state.GetBlendApplyCount() == 0, "new OpenGL state should not apply blend");
  state.SetBlendEnabled(false);
  failed |= Expect(state.GetBlendApplyCount() == 1, "first blend state write should be applied");
  state.SetBlendEnabled(false);
  failed |= Expect(state.GetBlendApplyCount() == 1, "same blend state should be cached");
  state.SetBlendEnabled(true);
  failed |= Expect(state.GetBlendEnabled(), "blend should be enabled");
  failed |= Expect(state.GetBlendApplyCount() == 2, "blend enable should be applied once");
  state.SetBlendEnabled(true);
  failed |= Expect(state.GetBlendApplyCount() == 2, "repeated blend enable should be skipped");
  state.SetBlendEnabled(false);
  failed |= Expect(!state.GetBlendEnabled(), "blend should be disabled again");
  failed |= Expect(state.GetBlendApplyCount() == 3, "blend disable should be applied once");

  vtkActor opaqueActor;
  vtkActor translucentActor;
  vtkActor hiddenActor;
  vtkActor edgeActor;
  translucentActor.GetProperty()->SetOpacity(0.35);
  hiddenActor.SetVisibility(false);
  hiddenActor.GetProperty()->SetOpacity(0.2);
  edgeActor.GetProperty()->SetOpacity(1.0);

  vtkRenderer renderer;
  renderer.AddActor(&opaqueActor);
  renderer.AddActor(&translucentActor);
  renderer.AddActor(&hiddenActor);
  renderer.AddActor(&edgeActor);

  vtkTranslucentPass pass;
  renderer.SetRenderPass(&pass);
  renderer.Render();

  failed |= Expect(pass.GetRenderCount() == 1, "translucent pass should be invoked once");
  failed |= Expect(pass.GetLastOpaqueCount() == 2, "opacity 1.0 actors should be opaque");
  failed |= Expect(pass.GetLastTranslucentCount() == 1, "opacity below 1.0 actor should be translucent");
  failed |= Expect(pass.GetLastSkippedCount() == 1, "hidden actors should be skipped");
  failed |= Expect(pass.GetBlendApplyCount() == 3, "translucent pass should disable, enable, then restore blend");
  failed |= Expect(!pass.GetLastBlendEnabled(), "translucent pass should restore blend to disabled");
  failed |= Expect(pass.GetOpaqueActor(0) == &opaqueActor, "opaque actor should keep insertion order");
  failed |= Expect(pass.GetOpaqueActor(1) == &edgeActor, "opacity 1.0 should stay opaque");
  failed |= Expect(pass.GetTranslucentActor(0) == &translucentActor, "translucent actor should be recorded");
  failed |= Expect(pass.GetTranslucentActor(1) == 0, "out of range translucent actor should return null");

  vtkDepthPeelingPass peeling;
  failed |= Expect(peeling.GetMaximumNumberOfPeels() == 4, "depth peeling should default to four peels");
  failed |= Expect(!peeling.IsAllocated(), "new depth peeling pass should not be allocated");
  failed |= Expect(!peeling.Allocate(0, 4), "invalid peel target width should be rejected");
  peeling.SetMaximumNumberOfPeels(3);
  failed |= Expect(peeling.GetMaximumNumberOfPeels() == 3, "maximum peels should be stored");
  failed |= Expect(peeling.Allocate(5, 4), "depth peeling pass should allocate peel targets");
  failed |= Expect(peeling.IsAllocated(), "depth peeling pass should report allocated targets");
  failed |= Expect(peeling.GetWidth() == 5, "depth peeling width should be stored");
  failed |= Expect(peeling.GetHeight() == 4, "depth peeling height should be stored");
  failed |= Expect(peeling.GetNumberOfAllocatedPeels() == 3, "depth peeling should allocate one target per peel");
  failed |= Expect(peeling.RenderPeels(&renderer), "depth peeling should render peel layers");
  failed |= Expect(peeling.GetLastPeelCount() == 3, "depth peeling should record rendered peel count");
  failed |= Expect(peeling.GetLastRendererActorCount() == renderer.GetNumberOfActors(), "depth peeling should remember renderer actor count");
  failed |= Expect(peeling.GetDepthImage(0) != 0, "first peel should expose depth image");
  failed |= Expect(peeling.GetDepthImage(0)->GetWidth() == 5, "depth image width should match target");
  failed |= Expect(peeling.GetDepthImage(0)->GetComponents() == 1, "depth image should be single component");
  failed |= Expect(peeling.GetDepthImage(2)->GetPixelComponent(0, 0, 0) < peeling.GetDepthImage(0)->GetPixelComponent(0, 0, 0), "later peels should store nearer teaching depth values");
  failed |= Expect(peeling.GetDepthImage(3) == 0, "out of range peel image should return null");
  peeling.ReleaseGraphicsResources();
  failed |= Expect(!peeling.IsAllocated(), "release should clear depth peeling targets");
  failed |= Expect(peeling.GetNumberOfAllocatedPeels() == 0, "release should clear peel target count");

  vtkRenderPass opaquePass;
  vtkTranslucentPass translucentPass;
  vtkRenderPass overlayPass;
  vtkRenderPassCollection categories;
  failed |= Expect(categories.GetNumberOfPasses() == 0, "new pass collection should be empty");
  failed |= Expect(categories.GetNumberOfPasses(vtkRenderPassCollection::OpaquePass) == 0, "new opaque category should be empty");
  categories.AddPass(vtkRenderPassCollection::OpaquePass, &opaquePass);
  categories.AddPass(vtkRenderPassCollection::TranslucentPass, &translucentPass);
  categories.AddPass(vtkRenderPassCollection::OverlayPass, &overlayPass);
  failed |= Expect(categories.GetNumberOfPasses() == 3, "pass collection should count all categories");
  failed |= Expect(categories.GetNumberOfPasses(vtkRenderPassCollection::OpaquePass) == 1, "opaque category should contain one pass");
  failed |= Expect(categories.GetNumberOfPasses(vtkRenderPassCollection::TranslucentPass) == 1, "translucent category should contain one pass");
  failed |= Expect(categories.GetNumberOfPasses(vtkRenderPassCollection::OverlayPass) == 1, "overlay category should contain one pass");
  failed |= Expect(categories.GetPass(vtkRenderPassCollection::OpaquePass, 0) == &opaquePass, "opaque pass should be retrievable");
  failed |= Expect(categories.GetPass(vtkRenderPassCollection::TranslucentPass, 0) == &translucentPass, "translucent pass should be retrievable");
  failed |= Expect(categories.GetPass(vtkRenderPassCollection::OverlayPass, 0) == &overlayPass, "overlay pass should be retrievable");
  failed |= Expect(categories.GetPass(vtkRenderPassCollection::OverlayPass, 1) == 0, "out of range category pass should return null");
  categories.RenderCategory(vtkRenderPassCollection::OpaquePass, &renderer);
  categories.RenderCategory(vtkRenderPassCollection::OverlayPass, &renderer);
  failed |= Expect(opaquePass.GetRenderCount() == 1, "opaque category render should invoke opaque pass");
  failed |= Expect(overlayPass.GetRenderCount() == 1, "overlay category render should invoke overlay pass");
  failed |= Expect(translucentPass.GetRenderCount() == 0, "unrendered category should not invoke translucent pass");
  categories.Clear();
  failed |= Expect(categories.GetNumberOfPasses() == 0, "clear should remove all categorized passes");

  vtkShaderCache cache;
  const char* vertexA = "void main(){ gl_Position = vec4(0.0); }";
  const char* fragmentA = "void main(){ gl_FragColor = vec4(1.0); }";
  const char* fragmentB = "void main(){ gl_FragColor = vec4(0.5); }";
  failed |= Expect(cache.GetNumberOfPrograms() == 0, "new shader cache should be empty");
  vtkShaderProgram* programA = cache.GetOrCreateProgram(vertexA, fragmentA);
  failed |= Expect(programA != 0, "shader cache should create a program");
  failed |= Expect(programA->GetLinked(), "cached shader program should be linked");
  failed |= Expect(cache.GetNumberOfPrograms() == 1, "shader cache should store first program");
  failed |= Expect(cache.GetMissCount() == 1, "first shader lookup should be a miss");
  failed |= Expect(cache.GetHitCount() == 0, "first shader lookup should not be a hit");
  vtkShaderProgram* programA2 = cache.GetOrCreateProgram(vertexA, fragmentA);
  failed |= Expect(programA2 == programA, "same shader sources should reuse cached program");
  failed |= Expect(cache.GetNumberOfPrograms() == 1, "shader cache should not duplicate same program");
  failed |= Expect(cache.GetHitCount() == 1, "second identical shader lookup should be a hit");
  vtkShaderProgram* programB = cache.GetOrCreateProgram(vertexA, fragmentB);
  failed |= Expect(programB != 0, "different shader sources should create a program");
  failed |= Expect(programB != programA, "different shader sources should not reuse first program");
  failed |= Expect(cache.GetNumberOfPrograms() == 2, "shader cache should store distinct programs");
  failed |= Expect(cache.GetMissCount() == 2, "different shader lookup should be a miss");
  failed |= Expect(cache.GetProgramKey(vertexA, fragmentA) == cache.GetProgramKey(vertexA, fragmentA), "same shader sources should produce stable key");
  failed |= Expect(cache.GetProgramKey(vertexA, fragmentA) != cache.GetProgramKey(vertexA, fragmentB), "different shader sources should produce different key");
  cache.Clear();
  failed |= Expect(cache.GetNumberOfPrograms() == 0, "clear should remove cached shader programs");

  vtkOpenGLBufferObject lifecycleBuffer;
  vtkOpenGLVertexArrayObject lifecycleVao;
  vtkTextureObject* lifecycleTexture = vtkTextureObject::New();
  vtkShaderCache lifecycleShaderCache;
  vtkOpenGLFramebufferObject lifecycleFbo;
  vtkTextureObject* fboColor = vtkTextureObject::New();
  const double bufferValues[] = { 1.0, 2.0, 3.0 };
  const unsigned char rgba[] = {
    255, 0, 0, 255,
    0, 255, 0, 255,
    0, 0, 255, 255,
    255, 255, 255, 255
  };
  lifecycleBuffer.Upload(bufferValues, 1, 3);
  lifecycleVao.Bind();
  lifecycleVao.AddAttributeArray("vertexMC", &lifecycleBuffer, 3);
  lifecycleTexture->Create2DFromRGBA(2, 2, rgba);
  lifecycleShaderCache.GetOrCreateProgram(vertexA, fragmentA);
  fboColor->Create2DFromRGBA(2, 2, rgba);
  lifecycleFbo.AttachColorTexture(fboColor);
  lifecycleFbo.Bind();

  vtkGPUResourceManager lifecycle;
  lifecycle.RegisterBuffer("vertices", &lifecycleBuffer);
  lifecycle.RegisterVertexArray("surface", &lifecycleVao);
  lifecycle.RegisterTexture("diffuse", lifecycleTexture);
  lifecycle.RegisterShaderCache("shaders", &lifecycleShaderCache);
  lifecycle.RegisterFramebuffer("offscreen", &lifecycleFbo);
  failed |= Expect(lifecycle.GetNumberOfTrackedResources() == 5, "resource manager should track all resource categories");
  failed |= Expect(lifecycle.GetNumberOfTrackedBuffers() == 1, "resource manager should track buffers");
  failed |= Expect(lifecycle.GetNumberOfTrackedVertexArrays() == 1, "resource manager should track vertex arrays");
  failed |= Expect(lifecycle.GetNumberOfTrackedTextures() == 1, "resource manager should track textures");
  failed |= Expect(lifecycle.GetNumberOfTrackedShaderCaches() == 1, "resource manager should track shader caches");
  failed |= Expect(lifecycle.GetNumberOfTrackedFramebuffers() == 1, "resource manager should track framebuffers");
  lifecycle.ReleaseAll();
  failed |= Expect(lifecycleBuffer.GetNumberOfTuples() == 0, "release all should release buffers");
  failed |= Expect(!lifecycleVao.GetIsBound(), "release all should release vertex arrays");
  failed |= Expect(!lifecycleTexture->IsCreated(), "release all should release textures");
  failed |= Expect(lifecycleShaderCache.GetNumberOfPrograms() == 0, "release all should clear shader caches");
  failed |= Expect(!lifecycleFbo.IsCreated(), "release all should release framebuffers");
  failed |= Expect(lifecycle.GetReleaseCount() == 1, "release all should increment release count");
  lifecycleTexture->UnRegister();
  fboColor->UnRegister();

  vtkPolyData meshA;
  failed |= Expect(meshA.GetBoundsComputeCount() == 0, "new polydata should not compute bounds before query");
  const int a0 = meshA.AddPoint(0.0, 0.0, 0.0);
  const int a1 = meshA.AddPoint(1.0, 0.0, 0.0);
  const int a2 = meshA.AddPoint(0.0, 1.0, 0.0);
  meshA.AddTriangle(a0, a1, a2);
  vtkBoundingBox meshABounds0 = meshA.GetBounds();
  failed |= Expect(meshABounds0.GetMax().x == 1.0, "polydata cached bounds first query should compute max x");
  failed |= Expect(meshA.GetBoundsComputeCount() == 1, "polydata first bounds query should compute once");
  const unsigned long meshABoundsTime0 = meshA.GetBoundsBuildTime();
  vtkBoundingBox meshABounds1 = meshA.GetBounds();
  failed |= Expect(meshABounds1.GetMax().y == 1.0, "polydata cached bounds second query should return same bounds");
  failed |= Expect(meshA.GetBoundsComputeCount() == 1, "polydata second bounds query should reuse cache");
  failed |= Expect(meshA.GetBoundsBuildTime() == meshABoundsTime0, "polydata reused bounds should keep build time");
  meshA.AddPoint(2.0, 3.0, 4.0);
  failed |= Expect(meshA.GetBoundsComputeCount() == 1, "polydata point edit should only invalidate cached bounds");
  vtkBoundingBox meshABounds2 = meshA.GetBounds();
  failed |= Expect(meshABounds2.GetMax().z == 4.0, "polydata invalidated bounds should include new point");
  failed |= Expect(meshA.GetBoundsComputeCount() == 2, "polydata invalidated bounds should recompute once");
  failed |= Expect(meshA.GetBoundsBuildTime() > meshABoundsTime0, "polydata recomputed bounds should update build time");

  vtkPolyData meshB;
  const int b0 = meshB.AddPoint(0.0, 0.0, 0.0);
  const int b1 = meshB.AddPoint(2.0, 0.0, 0.0);
  const int b2 = meshB.AddPoint(0.0, 2.0, 0.0);
  meshB.AddTriangle(b0, b1, b2);

  vtkOpenGLPolyDataMapper releaseMapper;
  releaseMapper.SetInputData(&meshA);
  releaseMapper.BuildBufferObjects();
  releaseMapper.BindVertexArray();
  failed |= Expect(releaseMapper.GetVertexBuffer()->GetNumberOfTuples() == 3, "mapper should build vertex buffer before release");
  failed |= Expect(releaseMapper.GetVertexArrayObject()->GetIsBound(), "mapper should bind VAO before release");
  failed |= Expect(releaseMapper.GetNumberOfMappedVertexIds() == 3, "mapper should track mapped ids before release");
  failed |= Expect(releaseMapper.GetBufferBuildTime() != 0, "mapper should store buffer build time before release");
  releaseMapper.ReleaseGraphicsResources();
  failed |= Expect(releaseMapper.GetResourceReleaseCount() == 1, "mapper release should increment release count");
  failed |= Expect(releaseMapper.GetVertexBuffer()->GetNumberOfTuples() == 0, "mapper release should clear vertex buffer");
  failed |= Expect(releaseMapper.GetNormalBuffer()->GetNumberOfTuples() == 0, "mapper release should clear normal buffer");
  failed |= Expect(!releaseMapper.GetVertexArrayObject()->GetIsBound(), "mapper release should unbind VAO");
  failed |= Expect(releaseMapper.GetNumberOfMappedVertexIds() == 0, "mapper release should clear mapped ids");
  failed |= Expect(releaseMapper.GetBufferBuildTime() == 0, "mapper release should clear buffer build time");

  releaseMapper.SetInputData(&meshA);
  releaseMapper.BuildBufferObjects();
  failed |= Expect(releaseMapper.GetVertexBuffer()->GetNumberOfTuples() == 3, "mapper should rebuild resources after release");
  releaseMapper.SetInputData(&meshB);
  failed |= Expect(releaseMapper.GetResourceReleaseCount() == 2, "changing mapper input should release old resources");
  failed |= Expect(releaseMapper.GetVertexBuffer()->GetNumberOfTuples() == 0, "input change should clear old vertex buffer");
  releaseMapper.BuildBufferObjects();
  failed |= Expect(releaseMapper.GetVertexBuffer()->GetValue(3) == 2.0, "mapper should rebuild buffer from new input");

  vtkOpenGLBackendSummary summary;
  failed |= Expect(summary.GetNumberOfObjects() >= 9, "OpenGL backend summary should list core backend objects");
  failed |= Expect(summary.HasObject("vtkOpenGLPolyDataMapper"), "summary should include OpenGL polydata mapper");
  failed |= Expect(summary.HasObject("vtkOpenGLBufferObject"), "summary should include buffer object");
  failed |= Expect(summary.HasObject("vtkOpenGLVertexArrayObject"), "summary should include vertex array object");
  failed |= Expect(summary.HasObject("vtkShaderProgram"), "summary should include shader program");
  failed |= Expect(summary.HasObject("vtkShaderCache"), "summary should include shader cache");
  failed |= Expect(summary.HasObject("vtkTextureObject"), "summary should include texture object");
  failed |= Expect(summary.HasObject("vtkOpenGLFramebufferObject"), "summary should include framebuffer object");
  failed |= Expect(summary.HasObject("vtkGPUResourceManager"), "summary should include GPU resource manager");
  failed |= Expect(summary.GetNumberOfRelations() >= 8, "OpenGL backend summary should list object relations");
  failed |= Expect(summary.HasRelation("vtkOpenGLPolyDataMapper", "vtkOpenGLBufferObject"), "summary should describe mapper to buffer relation");
  failed |= Expect(summary.HasRelation("vtkOpenGLPolyDataMapper", "vtkShaderProgram"), "summary should describe mapper to shader relation");
  failed |= Expect(summary.HasRelation("vtkOffscreenRenderTarget", "vtkOpenGLFramebufferObject"), "summary should describe offscreen target to FBO relation");
  failed |= Expect(summary.BuildText().find("OpenGL 后端") != std::string::npos, "summary text should be Chinese");
  failed |= Expect(summary.BuildText().find("vtkOpenGLPolyDataMapper -> vtkOpenGLBufferObject") != std::string::npos, "summary text should include relation lines");

  vtkOpenGLDebugViewer debugViewer;
  vtkOpenGLPolyDataMapper debugMapper;
  debugMapper.SetInputData(&meshB);
  debugMapper.BuildBufferObjects();
  debugMapper.BindVertexArray();
  vtkRenderPass debugOpaquePass;
  vtkTranslucentPass debugTranslucentPass;
  vtkRenderPassCollection debugPasses;
  debugPasses.AddPass(vtkRenderPassCollection::OpaquePass, &debugOpaquePass);
  debugPasses.AddPass(vtkRenderPassCollection::TranslucentPass, &debugTranslucentPass);
  vtkTextureObject* debugTexture = vtkTextureObject::New();
  debugTexture->Create2DFromRGBA(2, 2, rgba);
  vtkGPUResourceManager debugResources;
  debugResources.RegisterBuffer("vertices", debugMapper.GetVertexBuffer());
  debugResources.RegisterVertexArray("surface", debugMapper.GetVertexArrayObject());
  debugResources.RegisterTexture("debugTexture", debugTexture);
  debugResources.RegisterShaderCache("debugShaders", &cache);
  std::string debugText = debugViewer.BuildFrameReport(&debugMapper, &debugPasses, &debugResources);
  failed |= Expect(debugViewer.GetReportCount() == 1, "debug viewer should count generated reports");
  failed |= Expect(debugText.find("OpenGL 调试视图") != std::string::npos, "debug report should have Chinese title");
  failed |= Expect(debugText.find("Shader: linked") != std::string::npos, "debug report should include shader state");
  failed |= Expect(debugText.find("VertexBuffer tuples=3") != std::string::npos, "debug report should include vertex buffer tuples");
  failed |= Expect(debugText.find("VAO bound=true") != std::string::npos, "debug report should include VAO state");
  failed |= Expect(debugText.find("Texture: present=false") != std::string::npos, "debug report should include mapper texture state");
  failed |= Expect(debugText.find("Passes: total=2") != std::string::npos, "debug report should include pass count");
  failed |= Expect(debugText.find("Resources: total=4") != std::string::npos, "debug report should include resource count");
  failed |= Expect(debugViewer.GetLastReport().find("OpenGL 调试视图") != std::string::npos, "debug viewer should keep last report");
  debugTexture->UnRegister();

  vtkImageData image;
  failed |= Expect(image.IsA("vtkImageData"), "image data should report vtkImageData type");
  failed |= Expect(image.IsA("vtkDataSet"), "image data should derive from vtkDataSet");
  failed |= Expect(image.GetDataObjectType() == VTK_IMAGE_DATA, "image data should report image data object type");
  failed |= Expect(image.GetNumberOfPoints() == 0, "empty image should have no points");
  failed |= Expect(image.GetNumberOfCells() == 0, "empty image should have no cells");
  failed |= Expect(!image.AllocateScalars(0, 3, 2), "invalid image dimensions should be rejected");
  image.SetDimensions(4, 3, 2);
  failed |= Expect(image.GetDimension(0) == 4, "image x dimension should be stored");
  failed |= Expect(image.GetDimension(1) == 3, "image y dimension should be stored");
  failed |= Expect(image.GetDimension(2) == 2, "image z dimension should be stored");
  failed |= Expect(image.GetNumberOfPoints() == 24, "image point count should be dimensions product");
  failed |= Expect(image.GetNumberOfCells() == 6, "image cell count should be structured cell product");
  failed |= Expect(image.AllocateScalars(), "image should allocate scalar storage from dimensions");
  failed |= Expect(image.GetNumberOfScalarValues() == 24, "image scalar value count should match point count");
  image.SetScalarValue(2, 1, 1, 42.5);
  failed |= Expect(image.GetScalarValue(2, 1, 1) == 42.5, "image should store scalar value by ijk");
  failed |= Expect(image.GetScalarValue(-1, 0, 0) == 0.0, "out of range scalar read should return zero");
  failed |= Expect(!image.SetScalarValue(4, 0, 0, 1.0), "out of range scalar write should be rejected");
  image.SetDimensions(2, 2, 1);
  failed |= Expect(image.GetNumberOfScalarValues() == 0, "changing dimensions should clear stale scalars");
  failed |= Expect(image.GetNumberOfCells() == 1, "single-slice image should have xy cells");

  vtkImageData geometry;
  geometry.SetDimensions(3, 2, 2);
  geometry.SetOrigin(10.0, 20.0, 30.0);
  geometry.SetSpacing(0.5, 2.0, 3.0);
  failed |= Expect(geometry.GetOrigin().x == 10.0, "image origin x should be stored");
  failed |= Expect(geometry.GetOrigin().y == 20.0, "image origin y should be stored");
  failed |= Expect(geometry.GetOrigin().z == 30.0, "image origin z should be stored");
  failed |= Expect(geometry.GetSpacing().x == 0.5, "image spacing x should be stored");
  failed |= Expect(geometry.GetSpacing().y == 2.0, "image spacing y should be stored");
  failed |= Expect(geometry.GetSpacing().z == 3.0, "image spacing z should be stored");
  const vtkVec3 point = geometry.GetPoint(2, 1, 1);
  failed |= Expect(point.x == 11.0, "image point x should use origin plus i spacing");
  failed |= Expect(point.y == 22.0, "image point y should use origin plus j spacing");
  failed |= Expect(point.z == 33.0, "image point z should use origin plus k spacing");
  const vtkBoundingBox bounds = geometry.GetBounds();
  failed |= Expect(bounds.IsValid(), "image bounds should be valid for non-empty image");
  failed |= Expect(bounds.GetMin().x == 10.0, "image bounds min x should equal origin");
  failed |= Expect(bounds.GetMin().y == 20.0, "image bounds min y should equal origin");
  failed |= Expect(bounds.GetMin().z == 30.0, "image bounds min z should equal origin");
  failed |= Expect(bounds.GetMax().x == 11.0, "image bounds max x should use last i point");
  failed |= Expect(bounds.GetMax().y == 22.0, "image bounds max y should use last j point");
  failed |= Expect(bounds.GetMax().z == 33.0, "image bounds max z should use last k point");
  geometry.SetSpacing(-1.0, 0.0, 2.0);
  failed |= Expect(geometry.GetSpacing().x == 1.0, "invalid spacing x should fall back to one");
  failed |= Expect(geometry.GetSpacing().y == 1.0, "invalid spacing y should fall back to one");
  failed |= Expect(geometry.GetSpacing().z == 2.0, "valid spacing z should be kept");

  vtkImageData sliceImage;
  sliceImage.SetDimensions(4, 3, 2);
  sliceImage.SetOrigin(1.0, 2.0, 3.0);
  sliceImage.SetSpacing(0.5, 2.0, 10.0);
  sliceImage.AllocateScalars();
  for (int k = 0; k < sliceImage.GetDimension(2); ++k)
  {
    for (int j = 0; j < sliceImage.GetDimension(1); ++j)
    {
      for (int i = 0; i < sliceImage.GetDimension(0); ++i)
      {
        sliceImage.SetScalarValue(i, j, k, static_cast<double>(100 * k + 10 * j + i));
      }
    }
  }

  vtkImageSliceMapper sliceMapper;
  failed |= Expect(!sliceMapper.UpdateSlice(), "slice mapper without input should fail");
  sliceMapper.SetInputData(&sliceImage);
  sliceMapper.SetSliceIndex(1);
  failed |= Expect(sliceMapper.UpdateSlice(), "slice mapper should update valid slice");
  failed |= Expect(sliceMapper.GetSliceIndex() == 1, "slice index should be stored");
  failed |= Expect(sliceMapper.GetNumberOfSlicePoints() == 4, "slice mapper should expose four corner points");
  failed |= Expect(sliceMapper.GetSlicePoint(0).x == 1.0, "slice first point x should match image origin");
  failed |= Expect(sliceMapper.GetSlicePoint(0).y == 2.0, "slice first point y should match image origin");
  failed |= Expect(sliceMapper.GetSlicePoint(0).z == 13.0, "slice first point z should match selected k");
  failed |= Expect(sliceMapper.GetSlicePoint(2).x == 2.5, "slice opposite point x should use last i");
  failed |= Expect(sliceMapper.GetSlicePoint(2).y == 6.0, "slice opposite point y should use last j");
  failed |= Expect(sliceMapper.GetSlicePoint(2).z == 13.0, "slice opposite point z should stay on same k");
  failed |= Expect(sliceMapper.GetScalarMinimum() == 100.0, "slice scalar minimum should scan selected slice");
  failed |= Expect(sliceMapper.GetScalarMaximum() == 123.0, "slice scalar maximum should scan selected slice");
  failed |= Expect(sliceMapper.GetSliceBounds().IsValid(), "slice bounds should be valid");
  failed |= Expect(sliceMapper.GetSliceBounds().GetMax().x == 2.5, "slice bounds max x should match slice corner");
  sliceMapper.SetSliceIndex(2);
  failed |= Expect(!sliceMapper.UpdateSlice(), "out of range slice index should fail");

  vtkImageColorMapper colorMapper;
  failed |= Expect(!colorMapper.UpdateColors(), "color mapper without input should fail");
  colorMapper.SetInputData(&sliceImage);
  colorMapper.SetSliceIndex(1);
  failed |= Expect(colorMapper.UpdateColors(), "color mapper should map valid image slice");
  failed |= Expect(colorMapper.GetWidth() == 4, "color mapper width should match image x dimension");
  failed |= Expect(colorMapper.GetHeight() == 3, "color mapper height should match image y dimension");
  failed |= Expect(colorMapper.GetNumberOfPixels() == 12, "color mapper should expose one RGBA pixel per slice point");
  failed |= Expect(colorMapper.GetScalarMinimum() == 100.0, "color mapper should keep slice scalar minimum");
  failed |= Expect(colorMapper.GetScalarMaximum() == 123.0, "color mapper should keep slice scalar maximum");
  failed |= Expect(colorMapper.GetPixelComponent(0, 0, 0) == 0, "minimum scalar should map to black red");
  failed |= Expect(colorMapper.GetPixelComponent(0, 0, 1) == 0, "minimum scalar should map to black green");
  failed |= Expect(colorMapper.GetPixelComponent(0, 0, 2) == 0, "minimum scalar should map to black blue");
  failed |= Expect(colorMapper.GetPixelComponent(0, 0, 3) == 255, "mapped pixels should be opaque");
  failed |= Expect(colorMapper.GetPixelComponent(3, 2, 0) == 255, "maximum scalar should map to white red");
  failed |= Expect(colorMapper.GetPixelComponent(3, 2, 1) == 255, "maximum scalar should map to white green");
  failed |= Expect(colorMapper.GetPixelComponent(3, 2, 2) == 255, "maximum scalar should map to white blue");
  failed |= Expect(colorMapper.GetPixelComponent(4, 0, 0) == 0, "out of range pixel read should return zero");
  colorMapper.SetColorWindowLevel(20.0, 105.0);
  failed |= Expect(colorMapper.UpdateColors(), "window level color mapping should update");
  failed |= Expect(colorMapper.GetPixelComponent(0, 0, 0) == 64, "window level should remap low scalar");
  colorMapper.SetSliceIndex(2);
  failed |= Expect(!colorMapper.UpdateColors(), "color mapper should reject out of range slice");

  vtkStructuredGrid structured;
  failed |= Expect(structured.IsA("vtkStructuredGrid"), "structured grid should report vtkStructuredGrid type");
  failed |= Expect(structured.IsA("vtkDataSet"), "structured grid should derive from vtkDataSet");
  failed |= Expect(structured.GetDataObjectType() == VTK_STRUCTURED_GRID, "structured grid should report structured grid object type");
  failed |= Expect(structured.GetNumberOfPoints() == 0, "empty structured grid should have no points");
  failed |= Expect(!structured.AllocatePoints(0, 2, 1), "invalid structured grid dimensions should be rejected");
  failed |= Expect(structured.AllocatePoints(3, 2, 2), "structured grid should allocate explicit points");
  failed |= Expect(structured.GetDimension(0) == 3, "structured grid x dimension should be stored");
  failed |= Expect(structured.GetDimension(1) == 2, "structured grid y dimension should be stored");
  failed |= Expect(structured.GetDimension(2) == 2, "structured grid z dimension should be stored");
  failed |= Expect(structured.GetNumberOfPoints() == 12, "structured grid point count should be dimensions product");
  failed |= Expect(structured.GetNumberOfCells() == 2, "structured grid cell count should use structured topology");
  failed |= Expect(structured.ComputePointId(2, 1, 1) == 11, "structured grid point id should use x-fastest ordering");
  failed |= Expect(structured.ComputePointId(3, 0, 0) == -1, "out of range structured point id should fail");
  failed |= Expect(structured.SetPoint(2, 1, 1, 10.0, 20.0, 30.0), "structured grid should store explicit point coordinate");
  failed |= Expect(structured.GetPoint(2, 1, 1).x == 10.0, "structured grid point x should be explicit");
  failed |= Expect(structured.GetPoint(2, 1, 1).y == 20.0, "structured grid point y should be explicit");
  failed |= Expect(structured.GetPoint(2, 1, 1).z == 30.0, "structured grid point z should be explicit");
  failed |= Expect(!structured.SetPoint(3, 0, 0, 1.0, 1.0, 1.0), "out of range structured point write should fail");
  failed |= Expect(structured.GetPoint(3, 0, 0).x == 0.0, "out of range structured point read should return zero");

  for (int k = 0; k < structured.GetDimension(2); ++k)
  {
    for (int j = 0; j < structured.GetDimension(1); ++j)
    {
      for (int i = 0; i < structured.GetDimension(0); ++i)
      {
        structured.SetPoint(i, j, k,
          static_cast<double>(i),
          static_cast<double>(j * 10),
          static_cast<double>(k * 100));
      }
    }
  }
  const vtkBoundingBox structuredBounds = structured.GetBounds();
  failed |= Expect(structuredBounds.IsValid(), "structured grid bounds should be valid after points are allocated");
  failed |= Expect(structuredBounds.GetMin().x == 0.0, "structured grid bounds min x should scan explicit points");
  failed |= Expect(structuredBounds.GetMax().x == 2.0, "structured grid bounds max x should scan explicit points");
  failed |= Expect(structuredBounds.GetMax().y == 10.0, "structured grid bounds max y should scan explicit points");
  failed |= Expect(structuredBounds.GetMax().z == 100.0, "structured grid bounds max z should scan explicit points");

  vtkStructuredGrid cellGrid;
  cellGrid.AllocatePoints(3, 3, 2);
  failed |= Expect(cellGrid.GetNumberOfCells() == 4, "3x3x2 structured grid should contain four hexahedron cells");
  failed |= Expect(cellGrid.ComputeCellId(0, 0, 0) == 0, "first structured cell id should be zero");
  failed |= Expect(cellGrid.ComputeCellId(1, 0, 0) == 1, "cell id should advance fastest in x");
  failed |= Expect(cellGrid.ComputeCellId(0, 1, 0) == 2, "cell id should advance to next row after x cells");
  failed |= Expect(cellGrid.ComputeCellId(1, 1, 0) == 3, "last structured cell id should be three");
  failed |= Expect(cellGrid.ComputeCellId(2, 0, 0) == -1, "out of range cell i should fail");
  failed |= Expect(cellGrid.ComputeCellId(0, 0, 1) == -1, "out of range cell k should fail");

  failed |= Expect(cellGrid.GetCellPointId(0, 0) == cellGrid.ComputePointId(0, 0, 0), "cell corner 0 should be lower left front");
  failed |= Expect(cellGrid.GetCellPointId(0, 1) == cellGrid.ComputePointId(1, 0, 0), "cell corner 1 should advance in x");
  failed |= Expect(cellGrid.GetCellPointId(0, 2) == cellGrid.ComputePointId(1, 1, 0), "cell corner 2 should advance in x and y");
  failed |= Expect(cellGrid.GetCellPointId(0, 3) == cellGrid.ComputePointId(0, 1, 0), "cell corner 3 should close lower face");
  failed |= Expect(cellGrid.GetCellPointId(0, 4) == cellGrid.ComputePointId(0, 0, 1), "cell corner 4 should be upper left front");
  failed |= Expect(cellGrid.GetCellPointId(0, 7) == cellGrid.ComputePointId(0, 1, 1), "cell corner 7 should close upper face");
  failed |= Expect(cellGrid.GetCellPointId(4, 0) == -1, "out of range cell id should fail");
  failed |= Expect(cellGrid.GetCellPointId(0, 8) == -1, "out of range corner id should fail");

  std::vector<int> cornerCells = cellGrid.GetPointCellIds(cellGrid.ComputePointId(0, 0, 0));
  failed |= Expect(static_cast<int>(cornerCells.size()) == 1, "corner point should touch one structured cell");
  failed |= Expect(cornerCells[0] == 0, "corner point should touch first cell");
  std::vector<int> centerCells = cellGrid.GetPointCellIds(cellGrid.ComputePointId(1, 1, 0));
  failed |= Expect(static_cast<int>(centerCells.size()) == 4, "interior face point should touch four structured cells");
  failed |= Expect(centerCells[0] == 0, "point cell ids should include lower left cell");
  failed |= Expect(centerCells[3] == 3, "point cell ids should include upper right cell");
  std::vector<int> invalidCells = cellGrid.GetPointCellIds(-1);
  failed |= Expect(invalidCells.empty(), "invalid point id should return no touching cells");

  vtkRectilinearGrid rect;
  failed |= Expect(rect.IsA("vtkRectilinearGrid"), "rectilinear grid should report vtkRectilinearGrid type");
  failed |= Expect(rect.IsA("vtkDataSet"), "rectilinear grid should derive from vtkDataSet");
  failed |= Expect(rect.GetDataObjectType() == VTK_RECTILINEAR_GRID, "rectilinear grid should report rectilinear grid object type");
  failed |= Expect(!rect.AllocateCoordinates(0, 2, 1), "invalid rectilinear dimensions should be rejected");
  failed |= Expect(rect.AllocateCoordinates(3, 2, 2), "rectilinear grid should allocate coordinate arrays");
  failed |= Expect(rect.GetDimension(0) == 3, "rectilinear x dimension should be stored");
  failed |= Expect(rect.GetDimension(1) == 2, "rectilinear y dimension should be stored");
  failed |= Expect(rect.GetDimension(2) == 2, "rectilinear z dimension should be stored");
  failed |= Expect(rect.GetNumberOfPoints() == 12, "rectilinear point count should be dimensions product");
  failed |= Expect(rect.GetNumberOfCells() == 2, "rectilinear cell count should use structured topology");
  failed |= Expect(rect.SetXCoordinate(0, -1.0), "x coordinate should be writable");
  failed |= Expect(rect.SetXCoordinate(1, 0.5), "x coordinate should store nonuniform spacing");
  failed |= Expect(rect.SetXCoordinate(2, 3.0), "x coordinate should store last value");
  failed |= Expect(rect.SetYCoordinate(0, 10.0), "y coordinate should be writable");
  failed |= Expect(rect.SetYCoordinate(1, 15.0), "y coordinate should store last value");
  failed |= Expect(rect.SetZCoordinate(0, 100.0), "z coordinate should be writable");
  failed |= Expect(rect.SetZCoordinate(1, 130.0), "z coordinate should store last value");
  failed |= Expect(!rect.SetXCoordinate(3, 4.0), "out of range x coordinate write should fail");
  failed |= Expect(rect.GetXCoordinate(2) == 3.0, "x coordinate should be readable");
  failed |= Expect(rect.GetYCoordinate(1) == 15.0, "y coordinate should be readable");
  failed |= Expect(rect.GetZCoordinate(1) == 130.0, "z coordinate should be readable");
  failed |= Expect(rect.GetXCoordinate(3) == 0.0, "out of range coordinate read should return zero");
  failed |= Expect(rect.ComputePointId(2, 1, 1) == 11, "rectilinear point id should use x-fastest ordering");
  failed |= Expect(rect.ComputeCellId(1, 0, 0) == 1, "rectilinear cell id should use x-fastest ordering");
  const vtkVec3 rectPoint = rect.GetPoint(2, 1, 1);
  failed |= Expect(rectPoint.x == 3.0, "rectilinear point x should come from x coordinate array");
  failed |= Expect(rectPoint.y == 15.0, "rectilinear point y should come from y coordinate array");
  failed |= Expect(rectPoint.z == 130.0, "rectilinear point z should come from z coordinate array");
  failed |= Expect(rect.GetPoint(3, 0, 0).x == 0.0, "out of range rectilinear point should return zero");
  const vtkBoundingBox rectBounds = rect.GetBounds();
  failed |= Expect(rectBounds.IsValid(), "rectilinear bounds should be valid after coordinates are allocated");
  failed |= Expect(rectBounds.GetMin().x == -1.0, "rectilinear bounds min x should use coordinate array");
  failed |= Expect(rectBounds.GetMin().y == 10.0, "rectilinear bounds min y should use coordinate array");
  failed |= Expect(rectBounds.GetMin().z == 100.0, "rectilinear bounds min z should use coordinate array");
  failed |= Expect(rectBounds.GetMax().x == 3.0, "rectilinear bounds max x should use coordinate array");
  failed |= Expect(rectBounds.GetMax().y == 15.0, "rectilinear bounds max y should use coordinate array");
  failed |= Expect(rectBounds.GetMax().z == 130.0, "rectilinear bounds max z should use coordinate array");

  vtkUnstructuredGrid unstructured;
  failed |= Expect(unstructured.GetBoundsComputeCount() == 0, "new unstructured grid should not compute bounds before query");
  failed |= Expect(unstructured.IsA("vtkUnstructuredGrid"), "unstructured grid should report vtkUnstructuredGrid type");
  failed |= Expect(unstructured.IsA("vtkDataSet"), "unstructured grid should derive from vtkDataSet");
  failed |= Expect(unstructured.GetDataObjectType() == VTK_UNSTRUCTURED_GRID, "unstructured grid should report unstructured grid object type");
  failed |= Expect(unstructured.GetNumberOfPoints() == 0, "new unstructured grid should have no points");
  failed |= Expect(unstructured.GetNumberOfCells() == 0, "new unstructured grid should have no cells");
  const int u0 = unstructured.AddPoint(0.0, 0.0, 0.0);
  const int u1 = unstructured.AddPoint(1.0, 0.0, 0.0);
  const int u2 = unstructured.AddPoint(0.0, 1.0, 0.0);
  const int u3 = unstructured.AddPoint(0.0, 0.0, 1.0);
  failed |= Expect(u0 == 0, "first unstructured point id should be zero");
  failed |= Expect(u3 == 3, "unstructured point ids should append");
  failed |= Expect(unstructured.GetNumberOfPoints() == 4, "unstructured point count should update");
  failed |= Expect(unstructured.GetPoint(3).z == 1.0, "unstructured point coordinate should be readable");
  failed |= Expect(unstructured.GetPoint(4).x == 0.0, "out of range unstructured point should return zero");

  const int triangleIds[] = { u0, u1, u2 };
  const int tetraIds[] = { u0, u1, u2, u3 };
  failed |= Expect(unstructured.InsertNextCell(VTK_TRIANGLE, 3, triangleIds) == 0, "unstructured grid should insert triangle cell");
  failed |= Expect(unstructured.InsertNextCell(VTK_TETRA, 4, tetraIds) == 1, "unstructured grid should insert tetra cell");
  failed |= Expect(unstructured.GetNumberOfCells() == 2, "unstructured cell count should update");
  failed |= Expect(unstructured.GetCellType(0) == VTK_TRIANGLE, "first unstructured cell type should be triangle");
  failed |= Expect(unstructured.GetCellType(1) == VTK_TETRA, "second unstructured cell type should be tetra");
  failed |= Expect(unstructured.GetNumberOfCellPoints(0) == 3, "triangle cell should have three point ids");
  failed |= Expect(unstructured.GetNumberOfCellPoints(1) == 4, "tetra cell should have four point ids");
  failed |= Expect(unstructured.GetCellPointId(1, 3) == u3, "tetra cell should expose fourth point id");
  failed |= Expect(unstructured.GetCellPointId(2, 0) == -1, "out of range cell id should fail");
  failed |= Expect(unstructured.GetCellPointId(0, 3) == -1, "out of range local point id should fail");
  const int invalidIds[] = { u0, 99, u2 };
  failed |= Expect(unstructured.InsertNextCell(VTK_TRIANGLE, 3, invalidIds) == -1, "cell with invalid point id should be rejected");
  failed |= Expect(unstructured.InsertNextCell(VTK_TRIANGLE, 0, triangleIds) == -1, "cell with no points should be rejected");

  const vtkBoundingBox unstructuredBounds = unstructured.GetBounds();
  failed |= Expect(unstructuredBounds.IsValid(), "unstructured bounds should be valid after points are added");
  failed |= Expect(unstructuredBounds.GetMin().x == 0.0, "unstructured bounds min x should scan points");
  failed |= Expect(unstructuredBounds.GetMax().x == 1.0, "unstructured bounds max x should scan points");
  failed |= Expect(unstructuredBounds.GetMax().y == 1.0, "unstructured bounds max y should scan points");
  failed |= Expect(unstructuredBounds.GetMax().z == 1.0, "unstructured bounds max z should scan points");
  failed |= Expect(unstructured.GetBoundsComputeCount() == 1, "unstructured first bounds query should compute once");
  const unsigned long unstructuredBoundsTime0 = unstructured.GetBoundsBuildTime();
  failed |= Expect(unstructured.GetBounds().GetMax().z == 1.0, "unstructured second bounds query should reuse value");
  failed |= Expect(unstructured.GetBoundsComputeCount() == 1, "unstructured second bounds query should reuse cache");
  unstructured.AddPoint(3.0, 4.0, 5.0);
  failed |= Expect(unstructured.GetBoundsComputeCount() == 1, "unstructured point edit should only invalidate cached bounds");
  failed |= Expect(unstructured.GetBounds().GetMax().z == 5.0, "unstructured invalidated bounds should include new point");
  failed |= Expect(unstructured.GetBoundsComputeCount() == 2, "unstructured invalidated bounds should recompute once");
  failed |= Expect(unstructured.GetBoundsBuildTime() > unstructuredBoundsTime0, "unstructured recomputed bounds should update build time");

  vtkTetra tetra;
  failed |= Expect(tetra.GetCellType() == VTK_TETRA, "tetra cell should report VTK_TETRA type");
  failed |= Expect(tetra.GetNumberOfPoints() == 4, "tetra cell should have four points");
  failed |= Expect(tetra.SetPoint(0, 0.0, 0.0, 0.0), "tetra point 0 should be writable");
  failed |= Expect(tetra.SetPoint(1, 1.0, 0.0, 0.0), "tetra point 1 should be writable");
  failed |= Expect(tetra.SetPoint(2, 0.0, 1.0, 0.0), "tetra point 2 should be writable");
  failed |= Expect(tetra.SetPoint(3, 0.0, 0.0, 1.0), "tetra point 3 should be writable");
  failed |= Expect(!tetra.SetPoint(4, 0.0, 0.0, 0.0), "out of range tetra point write should fail");
  failed |= Expect(tetra.GetPoint(1).x == 1.0, "tetra point x should be readable");
  failed |= Expect(tetra.GetPoint(2).y == 1.0, "tetra point y should be readable");
  failed |= Expect(tetra.GetPoint(3).z == 1.0, "tetra point z should be readable");
  failed |= Expect(tetra.GetPoint(4).x == 0.0, "out of range tetra point read should return zero");
  const vtkBoundingBox tetraBounds = tetra.GetBounds();
  failed |= Expect(tetraBounds.IsValid(), "tetra bounds should be valid");
  failed |= Expect(tetraBounds.GetMin().x == 0.0, "tetra bounds min x should scan points");
  failed |= Expect(tetraBounds.GetMax().x == 1.0, "tetra bounds max x should scan points");
  failed |= Expect(tetraBounds.GetMax().y == 1.0, "tetra bounds max y should scan points");
  failed |= Expect(tetraBounds.GetMax().z == 1.0, "tetra bounds max z should scan points");
  const vtkVec3 tetraCenter = tetra.GetCenter();
  failed |= Expect(tetraCenter.x == 0.25, "tetra center x should average four points");
  failed |= Expect(tetraCenter.y == 0.25, "tetra center y should average four points");
  failed |= Expect(tetraCenter.z == 0.25, "tetra center z should average four points");
  failed |= Expect(tetra.ComputeVolume() > 0.166 && tetra.ComputeVolume() < 0.167, "unit tetra volume should be one sixth");

  vtkHexahedron hex;
  failed |= Expect(hex.GetCellType() == VTK_HEXAHEDRON, "hexahedron cell should report VTK_HEXAHEDRON type");
  failed |= Expect(hex.GetNumberOfPoints() == 8, "hexahedron cell should have eight points");
  failed |= Expect(hex.SetPoint(0, 0.0, 0.0, 0.0), "hexahedron point 0 should be writable");
  failed |= Expect(hex.SetPoint(1, 1.0, 0.0, 0.0), "hexahedron point 1 should be writable");
  failed |= Expect(hex.SetPoint(2, 1.0, 1.0, 0.0), "hexahedron point 2 should be writable");
  failed |= Expect(hex.SetPoint(3, 0.0, 1.0, 0.0), "hexahedron point 3 should be writable");
  failed |= Expect(hex.SetPoint(4, 0.0, 0.0, 1.0), "hexahedron point 4 should be writable");
  failed |= Expect(hex.SetPoint(5, 1.0, 0.0, 1.0), "hexahedron point 5 should be writable");
  failed |= Expect(hex.SetPoint(6, 1.0, 1.0, 1.0), "hexahedron point 6 should be writable");
  failed |= Expect(hex.SetPoint(7, 0.0, 1.0, 1.0), "hexahedron point 7 should be writable");
  failed |= Expect(!hex.SetPoint(8, 0.0, 0.0, 0.0), "out of range hexahedron point write should fail");
  failed |= Expect(hex.GetPoint(6).x == 1.0, "hexahedron point x should be readable");
  failed |= Expect(hex.GetPoint(6).y == 1.0, "hexahedron point y should be readable");
  failed |= Expect(hex.GetPoint(6).z == 1.0, "hexahedron point z should be readable");
  failed |= Expect(hex.GetPoint(8).x == 0.0, "out of range hexahedron point read should return zero");
  const vtkBoundingBox hexBounds = hex.GetBounds();
  failed |= Expect(hexBounds.IsValid(), "hexahedron bounds should be valid");
  failed |= Expect(hexBounds.GetMin().x == 0.0, "hexahedron bounds min x should scan points");
  failed |= Expect(hexBounds.GetMax().x == 1.0, "hexahedron bounds max x should scan points");
  failed |= Expect(hexBounds.GetMax().y == 1.0, "hexahedron bounds max y should scan points");
  failed |= Expect(hexBounds.GetMax().z == 1.0, "hexahedron bounds max z should scan points");
  const vtkVec3 hexCenter = hex.GetCenter();
  failed |= Expect(hexCenter.x == 0.5, "hexahedron center x should average eight points");
  failed |= Expect(hexCenter.y == 0.5, "hexahedron center y should average eight points");
  failed |= Expect(hexCenter.z == 0.5, "hexahedron center z should average eight points");
  failed |= Expect(hex.ComputeAxisAlignedVolume() == 1.0, "unit hexahedron axis aligned volume should be one");

  vtkGenericCell generic;
  failed |= Expect(generic.GetCellType() == VTK_EMPTY_CELL, "new generic cell should be empty");
  failed |= Expect(generic.GetNumberOfPoints() == 0, "new generic cell should have no points");
  failed |= Expect(generic.SetCell(&tetra), "generic cell should copy tetra");
  failed |= Expect(generic.GetCellType() == VTK_TETRA, "generic cell should report copied tetra type");
  failed |= Expect(generic.GetNumberOfPoints() == 4, "generic tetra should expose four points");
  failed |= Expect(generic.GetPoint(1).x == 1.0, "generic tetra point x should be readable");
  failed |= Expect(generic.GetCenter().x == 0.25, "generic tetra center x should match tetra");
  failed |= Expect(generic.GetBounds().GetMax().z == 1.0, "generic tetra bounds should match tetra");

  failed |= Expect(generic.SetCell(&hex), "generic cell should copy hexahedron");
  failed |= Expect(generic.GetCellType() == VTK_HEXAHEDRON, "generic cell should report copied hexahedron type");
  failed |= Expect(generic.GetNumberOfPoints() == 8, "generic hexahedron should expose eight points");
  failed |= Expect(generic.GetPoint(6).z == 1.0, "generic hexahedron point z should be readable");
  failed |= Expect(generic.GetCenter().x == 0.5, "generic hexahedron center x should match hexahedron");
  failed |= Expect(generic.GetBounds().GetMax().x == 1.0, "generic hexahedron bounds should match hexahedron");
  failed |= Expect(!generic.SetCell(static_cast<vtkTetra*>(0)), "generic cell should reject null tetra");
  failed |= Expect(generic.GetCellType() == VTK_EMPTY_CELL, "failed generic SetCell should clear cell type");

  vtkUnstructuredGrid locatorGrid;
  const int l0 = locatorGrid.AddPoint(0.0, 0.0, 0.0);
  const int l1 = locatorGrid.AddPoint(1.0, 0.0, 0.0);
  const int l2 = locatorGrid.AddPoint(0.0, 1.0, 0.0);
  const int l3 = locatorGrid.AddPoint(0.0, 0.0, 1.0);
  const int l4 = locatorGrid.AddPoint(2.0, 2.0, 2.0);
  const int l5 = locatorGrid.AddPoint(3.0, 2.0, 2.0);
  const int l6 = locatorGrid.AddPoint(2.0, 3.0, 2.0);
  const int l7 = locatorGrid.AddPoint(2.0, 2.0, 3.0);
  const int locatorTetra0[] = { l0, l1, l2, l3 };
  const int locatorTetra1[] = { l4, l5, l6, l7 };
  locatorGrid.InsertNextCell(VTK_TETRA, 4, locatorTetra0);
  locatorGrid.InsertNextCell(VTK_TETRA, 4, locatorTetra1);

  vtkCellLocator locator;
  failed |= Expect(!locator.BuildLocator(), "cell locator without input should fail");
  locator.SetDataSet(&locatorGrid);
  failed |= Expect(locator.BuildLocator(), "cell locator should build from unstructured grid");
  failed |= Expect(locator.GetNumberOfCells() == 2, "cell locator should cache one bounds per cell");
  failed |= Expect(locator.FindCell(0.25, 0.25, 0.25) == 0, "point inside first cell bounds should find first cell");
  failed |= Expect(locator.FindCell(2.25, 2.25, 2.25) == 1, "point inside second cell bounds should find second cell");
  failed |= Expect(locator.FindCell(9.0, 9.0, 9.0) == -1, "point outside all cell bounds should fail");
  failed |= Expect(locator.GetCellBounds(1).GetMax().z == 3.0, "cell locator should expose cached cell bounds");
  locator.SetDataSet(static_cast<vtkUnstructuredGrid*>(0));
  failed |= Expect(locator.GetNumberOfCells() == 0, "clearing locator input should clear cached cell bounds");

  vtkUnstructuredGrid pointLocatorGrid;
  pointLocatorGrid.AddPoint(0.0, 0.0, 0.0);
  pointLocatorGrid.AddPoint(2.0, 0.0, 0.0);
  pointLocatorGrid.AddPoint(0.0, 3.0, 0.0);
  pointLocatorGrid.AddPoint(0.0, 0.0, 4.0);

  vtkPointLocator pointLocator;
  failed |= Expect(!pointLocator.BuildLocator(), "point locator without input should fail");
  pointLocator.SetDataSet(&pointLocatorGrid);
  failed |= Expect(pointLocator.BuildLocator(), "point locator should build from unstructured grid");
  failed |= Expect(pointLocator.GetNumberOfPoints() == 4, "point locator should cache all input points");
  failed |= Expect(pointLocator.FindClosestPoint(0.1, 0.1, 0.1) == 0, "closest point near origin should be point 0");
  failed |= Expect(pointLocator.FindClosestPoint(1.8, 0.1, 0.0) == 1, "closest point near x axis point should be point 1");
  failed |= Expect(pointLocator.FindClosestPoint(0.0, 2.7, 0.2) == 2, "closest point near y axis point should be point 2");
  failed |= Expect(pointLocator.FindClosestPoint(0.1, 0.1, 3.7) == 3, "closest point near z axis point should be point 3");
  failed |= Expect(pointLocator.GetClosestPointDistance2() < 0.12, "point locator should store squared distance of last query");
  failed |= Expect(pointLocator.GetPoint(3).z == 4.0, "point locator should expose cached point coordinates");
  pointLocator.SetDataSet(static_cast<vtkUnstructuredGrid*>(0));
  failed |= Expect(pointLocator.GetNumberOfPoints() == 0, "clearing point locator input should clear cached points");
  failed |= Expect(pointLocator.FindClosestPoint(0.0, 0.0, 0.0) == -1, "empty point locator query should fail");

  vtkPointData attributes;
  vtkFloatArray temperature;
  temperature.SetName("temperature");
  temperature.InsertNextValue(10.0);
  temperature.InsertNextValue(20.0);
  vtkFloatArray normalsArray;
  normalsArray.SetName("normals");
  normalsArray.InsertNextTuple3(0.0, 0.0, 1.0);
  vtkFloatArray texcoords;
  texcoords.SetName("tcoords");
  texcoords.InsertNextTuple2(0.25, 0.75);

  attributes.SetScalars(&temperature);
  attributes.SetNormals(&normalsArray);
  attributes.SetTCoords(&texcoords);
  failed |= Expect(attributes.GetNumberOfArrays() == 3, "dataset attributes should store three arrays");
  failed |= Expect(attributes.GetArray(0) == &temperature, "dataset attributes should expose array by index");
  failed |= Expect(attributes.GetArray(1) == &normalsArray, "dataset attributes should preserve array insertion order");
  failed |= Expect(attributes.GetArrayName(2) == std::string("tcoords"), "dataset attributes should expose array name by index");
  failed |= Expect(attributes.GetArrayIndex("normals") == 1, "dataset attributes should find array index by name");
  failed |= Expect(attributes.HasArray("temperature"), "dataset attributes should report existing array names");
  failed |= Expect(!attributes.HasArray("missing"), "dataset attributes should reject missing array names");
  failed |= Expect(attributes.GetScalars() == attributes.GetArray("temperature"), "active scalars should be a named array");

  vtkDataSetAttributes copiedAttributes;
  copiedAttributes.CopyAttributeRolesFrom(&attributes);
  failed |= Expect(copiedAttributes.GetScalars() == &temperature, "copied roles should retain scalar pointer");
  failed |= Expect(copiedAttributes.GetNormals() == &normalsArray, "copied roles should retain normal pointer");
  failed |= Expect(copiedAttributes.GetTCoords() == &texcoords, "copied roles should retain tcoord pointer");
  failed |= Expect(copiedAttributes.GetNumberOfArrays() == 3, "copying roles should register role arrays");

  failed |= Expect(attributes.RemoveArray("normals"), "dataset attributes should remove array by name");
  failed |= Expect(attributes.GetNumberOfArrays() == 2, "removing an array should shrink attribute collection");
  failed |= Expect(attributes.GetNormals() == 0, "removing active normals should clear normal role");
  failed |= Expect(!attributes.RemoveArray("normals"), "removing a missing array should fail");
  failed |= Expect(attributes.GetArray(8) == 0, "out of range array index should return null");

  vtkFieldData fieldData;
  vtkFloatArray timeValues;
  timeValues.SetName("time");
  timeValues.InsertNextValue(0.0);
  timeValues.InsertNextValue(1.0);
  vtkFloatArray boundsHint;
  boundsHint.SetName("bounds_hint");
  boundsHint.InsertNextTuple3(-1.0, 0.0, 1.0);

  fieldData.AddArray(&timeValues);
  fieldData.AddArray(&boundsHint);
  failed |= Expect(fieldData.GetNumberOfArrays() == 2, "field data should store non geometric arrays");
  failed |= Expect(fieldData.GetArray("time") == &timeValues, "field data should find array by name");
  failed |= Expect(fieldData.GetArray(1) == &boundsHint, "field data should expose array by index");
  failed |= Expect(fieldData.GetArrayIndex("bounds_hint") == 1, "field data should find array index by name");
  failed |= Expect(fieldData.RemoveArray("time"), "field data should remove array by name");
  failed |= Expect(fieldData.GetNumberOfArrays() == 1, "field data remove should shrink collection");

  vtkDataObject* dataObject = vtkDataObject::New();
  failed |= Expect(dataObject->GetFieldData() != 0, "data object should expose field data");
  dataObject->GetFieldData()->AddArray(&timeValues);
  failed |= Expect(dataObject->GetFieldData()->GetArray("time") == &timeValues, "data object field data should store arrays");

  vtkDataObject* copiedObject = vtkDataObject::New();
  copiedObject->GetFieldData()->ShallowCopy(dataObject->GetFieldData());
  failed |= Expect(copiedObject->GetFieldData()->GetArray("time") == &timeValues, "field data shallow copy should share array pointers");
  copiedObject->UnRegister();
  dataObject->UnRegister();

  vtkIntArray ids;
  ids.SetName("ids");
  ids.InsertNextValue(7);
  ids.InsertNextValue(42);
  failed |= Expect(ids.GetNumberOfTuples() == 2, "int array should count scalar tuples");
  failed |= Expect(ids.GetComponent(1, 0) == 42.0, "int array should expose values through data array interface");
  ids.SetComponent(0, 0, 9.8);
  failed |= Expect(ids.GetValue(0) == 9, "int array should store integer values");

  vtkDoubleArray weights;
  weights.SetName("weights");
  weights.InsertNextTuple3(0.1, 0.2, 0.3);
  failed |= Expect(weights.GetNumberOfComponents() == 3, "double array tuple3 should set component count");
  failed |= Expect(weights.GetNumberOfTuples() == 1, "double array should count vector tuples");
  failed |= Expect(weights.GetComponent(0, 2) > 0.299 && weights.GetComponent(0, 2) < 0.301, "double array should preserve fractional values");

  vtkUnsignedCharArray colors;
  colors.SetName("colors");
  colors.SetNumberOfComponents(4);
  colors.InsertNextTuple4(255, 128, 64, 32);
  failed |= Expect(colors.GetNumberOfTuples() == 1, "unsigned char array should count RGBA tuples");
  failed |= Expect(colors.GetComponent(0, 0) == 255.0, "unsigned char array should expose first color component");
  colors.SetComponent(0, 1, 300.0);
  failed |= Expect(colors.GetValue(1) == 255, "unsigned char array should clamp high component values");
  colors.SetComponent(0, 2, -5.0);
  failed |= Expect(colors.GetValue(2) == 0, "unsigned char array should clamp low component values");

  vtkDataArray* copiedWeights = weights.NewDeepCopy();
  failed |= Expect(copiedWeights->GetNumberOfComponents() == 3, "typed array deep copy should preserve components");
  failed |= Expect(copiedWeights->GetComponent(0, 1) == weights.GetComponent(0, 1), "typed array deep copy should preserve values");
  delete copiedWeights;

  vtkTypedArrayDispatcher dispatcher;
  vtkArrayDispatchProbe floatProbe;
  failed |= Expect(dispatcher.Dispatch(&temperature, floatProbe), "dispatcher should accept float array");
  failed |= Expect(floatProbe.TypeName == "float", "dispatcher should report float array type");
  failed |= Expect(floatProbe.NumberOfTuples == temperature.GetNumberOfTuples(), "dispatcher should pass float array to worker");

  vtkArrayDispatchProbe doubleProbe;
  failed |= Expect(dispatcher.Dispatch(&weights, doubleProbe), "dispatcher should accept double array");
  failed |= Expect(doubleProbe.TypeName == "double", "dispatcher should report double array type");
  failed |= Expect(doubleProbe.FirstComponent > 0.099 && doubleProbe.FirstComponent < 0.101, "dispatcher should expose double array values");

  vtkArrayDispatchProbe intProbe;
  failed |= Expect(dispatcher.Dispatch(&ids, intProbe), "dispatcher should accept int array");
  failed |= Expect(intProbe.TypeName == "int", "dispatcher should report int array type");
  failed |= Expect(intProbe.FirstComponent == 9.0, "dispatcher should expose int array values");

  vtkArrayDispatchProbe colorProbe;
  failed |= Expect(dispatcher.Dispatch(&colors, colorProbe), "dispatcher should accept unsigned char array");
  failed |= Expect(colorProbe.TypeName == "unsigned char", "dispatcher should report unsigned char array type");
  failed |= Expect(colorProbe.FirstComponent == 255.0, "dispatcher should expose unsigned char values");
  failed |= Expect(!dispatcher.Dispatch(static_cast<vtkDataArray*>(0), colorProbe), "dispatcher should reject null arrays");

  vtkDataSetCopySummary copySummary;
  failed |= Expect(copySummary.GetNumberOfEntries() == 3, "copy summary should describe three copy modes");
  failed |= Expect(copySummary.GetEntryName(0) == std::string("CopyStructure"), "copy summary first entry should be CopyStructure");
  failed |= Expect(copySummary.GetEntryName(1) == std::string("ShallowCopy"), "copy summary second entry should be ShallowCopy");
  failed |= Expect(copySummary.GetEntryName(2) == std::string("DeepCopy"), "copy summary third entry should be DeepCopy");
  failed |= Expect(copySummary.CopiesGeometry("CopyStructure"), "CopyStructure should copy geometry");
  failed |= Expect(copySummary.CopiesTopology("CopyStructure"), "CopyStructure should copy topology");
  failed |= Expect(!copySummary.CopiesAttributes("CopyStructure"), "CopyStructure should not copy attributes");
  failed |= Expect(copySummary.CopiesAttributes("ShallowCopy"), "ShallowCopy should copy attribute references");
  failed |= Expect(!copySummary.OwnsAttributeCopies("ShallowCopy"), "ShallowCopy should not own attribute copies");
  failed |= Expect(copySummary.CopiesAttributes("DeepCopy"), "DeepCopy should copy attributes");
  failed |= Expect(copySummary.OwnsAttributeCopies("DeepCopy"), "DeepCopy should own copied arrays");
  failed |= Expect(copySummary.BuildText().find("结构拷贝") != std::string::npos, "copy summary text should be Chinese");

  vtkPolyData copySource;
  const int cs0 = copySource.AddPoint(0.0, 0.0, 0.0);
  const int cs1 = copySource.AddPoint(1.0, 0.0, 0.0);
  const int cs2 = copySource.AddPoint(0.0, 1.0, 0.0);
  copySource.AddTriangle(cs0, cs1, cs2);
  vtkFloatArray copyScalars;
  copyScalars.SetName("copy_scalars");
  copyScalars.InsertNextValue(1.0);
  copyScalars.InsertNextValue(2.0);
  copyScalars.InsertNextValue(3.0);
  copySource.GetPointData()->SetScalars(&copyScalars);

  vtkPolyData structureOnly;
  structureOnly.CopyStructure(&copySource);
  failed |= Expect(structureOnly.GetNumberOfPoints() == copySource.GetNumberOfPoints(), "CopyStructure should copy points");
  failed |= Expect(structureOnly.GetNumberOfCells() == copySource.GetNumberOfCells(), "CopyStructure should copy topology");
  failed |= Expect(structureOnly.GetPointData()->GetScalars() == 0, "CopyStructure should not copy point scalars");

  vtkPolyData shallowCopy;
  shallowCopy.ShallowCopy(&copySource);
  failed |= Expect(shallowCopy.GetPointData()->GetScalars() == &copyScalars, "ShallowCopy should share source scalar array pointer");

  vtkPolyData deepCopy;
  deepCopy.DeepCopy(&copySource);
  failed |= Expect(deepCopy.GetPointData()->GetScalars() != 0, "DeepCopy should create scalar array");
  failed |= Expect(deepCopy.GetPointData()->GetScalars() != &copyScalars, "DeepCopy should not share source scalar array pointer");
  failed |= Expect(deepCopy.GetPointData()->GetScalars()->GetComponent(2, 0) == 3.0, "DeepCopy should preserve scalar values");

  vtkDataSetOverview dataSetOverview;
  failed |= Expect(dataSetOverview.GetNumberOfObjects() >= 10, "dataset overview should list core data objects");
  failed |= Expect(dataSetOverview.HasObject("vtkDataObject"), "dataset overview should include vtkDataObject");
  failed |= Expect(dataSetOverview.HasObject("vtkDataSet"), "dataset overview should include vtkDataSet");
  failed |= Expect(dataSetOverview.HasObject("vtkPolyData"), "dataset overview should include vtkPolyData");
  failed |= Expect(dataSetOverview.HasObject("vtkImageData"), "dataset overview should include vtkImageData");
  failed |= Expect(dataSetOverview.HasObject("vtkStructuredGrid"), "dataset overview should include vtkStructuredGrid");
  failed |= Expect(dataSetOverview.HasObject("vtkRectilinearGrid"), "dataset overview should include vtkRectilinearGrid");
  failed |= Expect(dataSetOverview.HasObject("vtkUnstructuredGrid"), "dataset overview should include vtkUnstructuredGrid");
  failed |= Expect(dataSetOverview.HasObject("vtkDataSetAttributes"), "dataset overview should include dataset attributes");
  failed |= Expect(dataSetOverview.HasObject("vtkDataArray"), "dataset overview should include data array");
  failed |= Expect(dataSetOverview.HasObject("vtkFieldData"), "dataset overview should include field data");
  failed |= Expect(dataSetOverview.HasRelation("vtkDataObject", "vtkFieldData"), "dataset overview should connect data object to field data");
  failed |= Expect(dataSetOverview.HasRelation("vtkDataSet", "vtkDataObject"), "dataset overview should connect dataset to data object");
  failed |= Expect(dataSetOverview.HasRelation("vtkPolyData", "vtkDataSet"), "dataset overview should connect polydata to dataset");
  failed |= Expect(dataSetOverview.HasRelation("vtkDataSetAttributes", "vtkDataArray"), "dataset overview should connect attributes to arrays");
  failed |= Expect(dataSetOverview.HasRelation("vtkUnstructuredGrid", "vtkCellLocator"), "dataset overview should connect unstructured grid to cell locator");
  failed |= Expect(dataSetOverview.BuildText().find("数据集体系总览") != std::string::npos, "dataset overview text should be Chinese");
  failed |= Expect(dataSetOverview.BuildText().find("vtkDataObject -> vtkFieldData") != std::string::npos, "dataset overview text should include relation lines");

  vtkInformationKey wholeExtentKey("WHOLE_EXTENT", "vtkStreamingDemandDrivenPipeline");
  failed |= Expect(wholeExtentKey.GetName() == std::string("WHOLE_EXTENT"), "information key should expose name");
  failed |= Expect(wholeExtentKey.GetLocation() == std::string("vtkStreamingDemandDrivenPipeline"), "information key should expose location");
  failed |= Expect(wholeExtentKey.GetFullName() == std::string("vtkStreamingDemandDrivenPipeline::WHOLE_EXTENT"), "information key should expose full name");
  failed |= Expect(wholeExtentKey.Matches("WHOLE_EXTENT", "vtkStreamingDemandDrivenPipeline"), "information key should match name and location");
  failed |= Expect(!wholeExtentKey.Matches("WHOLE_EXTENT", "other"), "information key should reject wrong location");

  vtkInformation infoWithKeys;
  vtkInformationKey pieceKey("UPDATE_PIECE_NUMBER", "vtkStreamingDemandDrivenPipeline");
  vtkInformationKey sourceNameKey("SOURCE_NAME", "MiniVTK");
  infoWithKeys.SetInteger(&pieceKey, 2);
  failed |= Expect(infoWithKeys.GetInteger(&pieceKey) == 2, "information should get integer with key object");
  failed |= Expect(infoWithKeys.Has(&pieceKey), "information should report key object presence");
  infoWithKeys.SetString(&sourceNameKey, "reader");
  failed |= Expect(std::string(infoWithKeys.GetString(&sourceNameKey)) == "reader", "information should get string with key object");
  const int wholeExtent[6] = { 0, 9, 0, 4, 0, 1 };
  int copiedExtent[6] = { 0, 0, 0, 0, 0, 0 };
  int defaultExtent[6] = { -1, -1, -1, -1, -1, -1 };
  infoWithKeys.SetExtent(&wholeExtentKey, wholeExtent);
  infoWithKeys.GetExtent(&wholeExtentKey, copiedExtent, defaultExtent);
  failed |= Expect(copiedExtent[1] == 9, "information should get extent with key object");
  vtkInformationKey missingKey("MISSING", "MiniVTK");
  infoWithKeys.GetExtent(&missingKey, copiedExtent, defaultExtent);
  failed |= Expect(copiedExtent[0] == -1, "missing key object extent should use default");

  vtkInformation typedInfo;
  vtkInformationIntegerKey updatePieceKey("UPDATE_PIECE_NUMBER", "vtkStreamingDemandDrivenPipeline");
  updatePieceKey.Set(&typedInfo, 4);
  failed |= Expect(updatePieceKey.Get(&typedInfo) == 4, "integer information key should set and get integer values");
  failed |= Expect(updatePieceKey.Get(&typedInfo, 9) == 4, "integer information key should ignore default when present");
  vtkInformationIntegerKey missingPieceKey("MISSING_PIECE", "vtkStreamingDemandDrivenPipeline");
  failed |= Expect(missingPieceKey.Get(&typedInfo, 9) == 9, "missing integer information key should return default");

  vtkInformationStringKey algorithmNameKey("ALGORITHM_NAME", "MiniVTK");
  algorithmNameKey.Set(&typedInfo, "contour");
  failed |= Expect(std::string(algorithmNameKey.Get(&typedInfo)) == "contour", "string information key should set and get string values");
  vtkInformationStringKey missingNameKey("MISSING_NAME", "MiniVTK");
  failed |= Expect(std::string(missingNameKey.Get(&typedInfo, "none")) == "none", "missing string information key should return default");

  vtkInformationDoubleVectorKey spacingKey("SPACING", "vtkDataObject", 3);
  const double spacingValues[3] = { 1.0, 2.5, 4.0 };
  double spacingOut[3] = { 0.0, 0.0, 0.0 };
  double spacingDefault[3] = { -1.0, -1.0, -1.0 };
  spacingKey.Set(&typedInfo, spacingValues);
  spacingKey.Get(&typedInfo, spacingOut, spacingDefault);
  failed |= Expect(spacingOut[0] == 1.0, "double vector key should get first component");
  failed |= Expect(spacingOut[1] == 2.5, "double vector key should get second component");
  failed |= Expect(spacingOut[2] == 4.0, "double vector key should get third component");
  vtkInformationDoubleVectorKey originKey("ORIGIN", "vtkDataObject", 3);
  originKey.Get(&typedInfo, spacingOut, spacingDefault);
  failed |= Expect(spacingOut[0] == -1.0, "missing double vector key should use default values");
  failed |= Expect(spacingKey.GetLength() == 3, "double vector key should expose fixed length");
  failed |= Expect(spacingKey.GetValueType() == std::string("double-vector"), "double vector key should expose value type");
  failed |= Expect(updatePieceKey.GetValueType() == std::string("integer"), "integer key should expose value type");
  failed |= Expect(algorithmNameKey.GetValueType() == std::string("string"), "string key should expose value type");

  vtkRequestProbeAlgorithm requestProbe;
  const int probeExtent[6] = { 0, 5, 0, 6, 0, 7 };
  requestProbe.SetUpdateExtent(probeExtent);
  requestProbe.Update();
  vtkExecutive* requestExecutive = requestProbe.GetExecutive();
  failed |= Expect(requestProbe.InformationCount == 1, "executive should call RequestInformation once");
  failed |= Expect(requestProbe.UpdateExtentCount == 1, "executive should call RequestUpdateExtent once");
  failed |= Expect(requestProbe.DataCount == 1, "executive should call RequestData once");
  failed |= Expect(requestExecutive->GetUpdateCount() == 1, "executive should still count one update call");
  failed |= Expect(requestExecutive->GetNumberOfRequests() == 3, "executive should record three request phases");
  failed |= Expect(requestExecutive->GetRequestType(0) == VTK_REQUEST_INFORMATION, "first request should be REQUEST_INFORMATION");
  failed |= Expect(requestExecutive->GetRequestType(1) == VTK_REQUEST_UPDATE_EXTENT, "second request should be REQUEST_UPDATE_EXTENT");
  failed |= Expect(requestExecutive->GetRequestType(2) == VTK_REQUEST_DATA, "third request should be REQUEST_DATA");
  failed |= Expect(std::string(requestExecutive->GetRequestName(0)) == "REQUEST_INFORMATION", "executive should name information request");
  failed |= Expect(std::string(requestExecutive->GetRequestName(1)) == "REQUEST_UPDATE_EXTENT", "executive should name update extent request");
  failed |= Expect(std::string(requestExecutive->GetRequestName(2)) == "REQUEST_DATA", "executive should name data request");
  failed |= Expect(requestExecutive->GetLastRequestType() == VTK_REQUEST_DATA, "last request should remain data request");
  int recordedExtent[6] = { 0, 0, 0, 0, 0, 0 };
  requestExecutive->GetRequest(1)->GetInformation()->GetExtent("update-extent", recordedExtent, defaultExtent);
  failed |= Expect(recordedExtent[5] == 7, "update extent request should carry requested extent");

  vtkRequestProbeAlgorithm timestampProbe;
  failed |= Expect(timestampProbe.GetExecuteTime() == 0, "new algorithm should not have execute time");
  failed |= Expect(timestampProbe.GetBuildTime() == timestampProbe.GetExecuteTime(), "build time should alias execute time in teaching pipeline");
  const unsigned long initialAlgorithmTime = timestampProbe.GetAlgorithmMTime();
  failed |= Expect(initialAlgorithmTime == timestampProbe.GetMTime(), "algorithm timestamp should expose object mtime");
  failed |= Expect(timestampProbe.GetOutputDataMTime() == timestampProbe.GetOutput()->GetMTime(), "data timestamp should expose output data mtime");
  timestampProbe.Update();
  failed |= Expect(timestampProbe.GetExecuteTime() > initialAlgorithmTime, "execute time should update after first execution");
  const unsigned long firstExecuteTime = timestampProbe.GetExecuteTime();
  const unsigned long firstDataTime = timestampProbe.GetOutputDataMTime();
  failed |= Expect(firstDataTime > initialAlgorithmTime, "output data mtime should update when RequestData writes output");
  timestampProbe.Update();
  failed |= Expect(timestampProbe.GetExecuteTime() == firstExecuteTime, "cache hit should keep execute time unchanged");
  timestampProbe.SetDebugName("timestamp-probe");
  failed |= Expect(timestampProbe.GetAlgorithmMTime() > firstExecuteTime, "algorithm mtime should change after algorithm Modified");
  failed |= Expect(timestampProbe.GetOutputDataMTime() == firstDataTime, "algorithm Modified should not change output data mtime");
  timestampProbe.GetOutput()->AddPoint(9.0, 9.0, 9.0);
  failed |= Expect(timestampProbe.GetOutputDataMTime() > firstDataTime, "direct output edit should change data mtime");

  vtkRequestProbeAlgorithm demandProbe;
  vtkExecutive* demandExecutive = demandProbe.GetExecutive();
  failed |= Expect(!demandExecutive->GetLastDataRequestExecuted(), "new executive should not report executed data request");
  failed |= Expect(demandExecutive->GetSkippedDataRequestCount() == 0, "new executive should not have skipped data requests");
  demandProbe.Update();
  failed |= Expect(demandExecutive->GetLastDataRequestExecuted(), "first update should execute data request");
  failed |= Expect(demandProbe.DataCount == 1, "first demand-driven update should call RequestData");
  demandProbe.Update();
  failed |= Expect(!demandExecutive->GetLastDataRequestExecuted(), "cache hit should skip data execution in executive");
  failed |= Expect(demandExecutive->GetSkippedDataRequestCount() == 1, "executive should count skipped data request");
  failed |= Expect(demandProbe.DataCount == 1, "cache hit should not call RequestData again");
  demandProbe.SetDebugName("demand-probe");
  demandProbe.Update();
  failed |= Expect(demandExecutive->GetLastDataRequestExecuted(), "algorithm Modified should make executive execute data request again");
  failed |= Expect(demandProbe.DataCount == 2, "modified algorithm should call RequestData again");

  vtkRequestProbeAlgorithm roleSource;
  failed |= Expect(roleSource.IsSourceAlgorithm(), "algorithm with outputs and no inputs should be a source");
  failed |= Expect(!roleSource.IsFilterAlgorithm(), "source should not be reported as filter");
  failed |= Expect(std::string(roleSource.GetAlgorithmRoleName()) == "source", "source role should be named source");

  vtkCleanPolyData roleFilter;
  roleFilter.SetInputConnection(roleSource.GetOutputPort());
  failed |= Expect(roleFilter.IsFilterAlgorithm(), "algorithm with input and output should be a filter");
  failed |= Expect(std::string(roleFilter.GetAlgorithmRoleName()) == "filter", "filter role should be named filter");

  vtkRequestProbeAlgorithm roleSink;
  roleSink.SetNumberOfOutputPorts(0);
  roleSink.SetInputConnection(roleSource.GetOutputPort());
  failed |= Expect(roleSink.IsSinkAlgorithm(), "algorithm with inputs and no outputs should be a sink");
  failed |= Expect(roleSink.GetOutputPort() == 0, "sink should not expose output port");
  failed |= Expect(std::string(roleSink.GetAlgorithmRoleName()) == "sink", "sink role should be named sink");

  vtkRequestProbeAlgorithm leftSource;
  vtkRequestProbeAlgorithm rightSource;
  leftSource.Update();
  rightSource.Update();
  rightSource.GetOutput()->AddPoint(1.0, 0.0, 0.0);
  vtkTwoInputPolyDataFilter twoInputFilter;
  twoInputFilter.SetInputConnection(0, leftSource.GetOutputPort());
  twoInputFilter.SetInputConnection(1, rightSource.GetOutputPort());
  failed |= Expect(twoInputFilter.GetNumberOfInputPorts() == 2, "two input filter should expose two input ports after connections");
  failed |= Expect(twoInputFilter.IsFilterAlgorithm(), "two input filter with inputs and output should be a filter");
  twoInputFilter.Update();
  failed |= Expect(twoInputFilter.GetInputPointCount(0) == 1, "two input filter should read first input point count");
  failed |= Expect(twoInputFilter.GetInputPointCount(1) == 2, "two input filter should read second input point count");
  failed |= Expect(twoInputFilter.GetOutput()->GetNumberOfPoints() == 3, "two input filter should combine both input point counts into output");

  vtkRequestProbeAlgorithm appendLeftSource;
  appendLeftSource.GetOutput()->Clear();
  appendLeftSource.GetOutput()->AddPoint(0.0, 0.0, 0.0);
  appendLeftSource.GetOutput()->AddPoint(1.0, 0.0, 0.0);
  appendLeftSource.GetOutput()->AddPoint(0.0, 1.0, 0.0);
  appendLeftSource.GetOutput()->AddTriangle(0, 1, 2);
  vtkRequestProbeAlgorithm appendRightSource;
  appendRightSource.GetOutput()->Clear();
  appendRightSource.GetOutput()->AddPoint(0.0, 0.0, 1.0);
  appendRightSource.GetOutput()->AddPoint(1.0, 0.0, 1.0);
  appendRightSource.GetOutput()->AddPoint(0.0, 1.0, 1.0);
  appendRightSource.GetOutput()->AddTriangle(0, 1, 2);
  vtkAppendPolyData appendFilter;
  appendFilter.SetInputConnection(0, appendLeftSource.GetOutputPort());
  appendFilter.SetInputConnection(1, appendRightSource.GetOutputPort());
  appendFilter.Update();
  failed |= Expect(appendFilter.GetOutput()->GetNumberOfPoints() == 6, "append should copy points from both inputs");
  failed |= Expect(appendFilter.GetOutput()->GetNumberOfTriangles() == 2, "append should copy triangles from both inputs");
  const std::array<int, 3>& appendedTriangle = appendFilter.GetOutput()->GetTriangle(1);
  failed |= Expect(appendedTriangle[0] == 3 && appendedTriangle[1] == 4 && appendedTriangle[2] == 5, "append should offset second input triangle ids");

  vtkRequestProbeAlgorithm passSource;
  passSource.GetOutput()->Clear();
  passSource.GetOutput()->AddPoint(0.0, 0.0, 0.0);
  passSource.GetOutput()->AddPoint(1.0, 0.0, 0.0);
  passSource.GetOutput()->AddPoint(0.0, 1.0, 0.0);
  passSource.GetOutput()->AddTriangle(0, 1, 2);
  vtkPassThroughFilter passThrough;
  passThrough.SetInputConnection(passSource.GetOutputPort());
  passThrough.Update();
  failed |= Expect(passThrough.GetOutput()->GetNumberOfPoints() == 3, "pass through should copy input points");
  failed |= Expect(passThrough.GetOutput()->GetNumberOfTriangles() == 1, "pass through should copy input triangles");
  failed |= Expect(passThrough.GetPassCount() == 1, "pass through should record one data pass");
  passThrough.Update();
  failed |= Expect(passThrough.GetPassCount() == 1, "cache hit should not run pass through again");
  passSource.GetOutput()->AddPoint(0.0, 0.0, 1.0);
  passThrough.Update();
  failed |= Expect(passThrough.GetOutput()->GetNumberOfPoints() == 4, "pass through should update after input data changes");
  failed |= Expect(passThrough.GetPassCount() == 2, "input modification should run pass through again");

  vtkStreamingExtentSource streamingSource;
  const int wholeStreamingExtent[6] = { 0, 9, 0, 9, 0, 0 };
  const int requestedStreamingExtent[6] = { 2, 4, 3, 5, 0, 0 };
  int copiedStreamingExtent[6] = { 0, 0, 0, 0, 0, 0 };
  streamingSource.SetWholeExtent(wholeStreamingExtent);
  streamingSource.SetUpdateExtent(requestedStreamingExtent);
  streamingSource.Update();
  failed |= Expect(streamingSource.GetLastGeneratedExtent(copiedStreamingExtent), "streaming source should record generated extent");
  failed |= Expect(copiedStreamingExtent[0] == 2 && copiedStreamingExtent[1] == 4, "streaming source should use requested x extent");
  failed |= Expect(copiedStreamingExtent[2] == 3 && copiedStreamingExtent[3] == 5, "streaming source should use requested y extent");
  failed |= Expect(streamingSource.GetOutput()->GetNumberOfPoints() == 9, "streaming source should generate only requested extent points");
  streamingSource.ClearUpdateExtent();
  streamingSource.Update();
  failed |= Expect(streamingSource.GetOutput()->GetNumberOfPoints() == 100, "streaming source should generate whole extent when no update extent is requested");

  vtkStreamingImageSource streamingImage;
  const int imageWholeExtent[6] = { 0, 9, 0, 4, 0, 1 };
  const int imageUpdateExtent[6] = { 4, 6, 1, 2, 1, 1 };
  int generatedImageExtent[6] = { 0, 0, 0, 0, 0, 0 };
  streamingImage.SetWholeExtent(imageWholeExtent);
  streamingImage.SetUpdateExtent(imageUpdateExtent);
  streamingImage.Update();
  failed |= Expect(streamingImage.GetLastGeneratedExtent(generatedImageExtent), "streaming image source should record generated extent");
  failed |= Expect(generatedImageExtent[0] == 4 && generatedImageExtent[1] == 6, "streaming image should use requested x extent");
  failed |= Expect(streamingImage.GetOutput()->GetDimension(0) == 3, "streaming image x dimension should match requested extent width");
  failed |= Expect(streamingImage.GetOutput()->GetDimension(1) == 2, "streaming image y dimension should match requested extent height");
  failed |= Expect(streamingImage.GetOutput()->GetDimension(2) == 1, "streaming image z dimension should match requested extent depth");
  failed |= Expect(streamingImage.GetOutput()->GetNumberOfScalarValues() == 6, "streaming image should allocate scalars for requested block");
  failed |= Expect(streamingImage.GetOutput()->GetScalarValue(0, 0, 0) == 411.0, "streaming image scalar should encode global ijk at local origin");

  vtkAbortProbeAlgorithm abortProbe;
  failed |= Expect(!abortProbe.GetAbortExecute(), "new algorithm should not be aborted");
  abortProbe.Update();
  failed |= Expect(abortProbe.GetAbortExecute(), "algorithm should expose abort flag after cancellation");
  failed |= Expect(abortProbe.GetExecutive()->GetLastDataRequestAborted(), "executive should record aborted data request");
  failed |= Expect(abortProbe.Iterations == 3, "abort should stop long request after third iteration");
  failed |= Expect(abortProbe.GetOutput()->GetNumberOfPoints() == 3, "aborted algorithm should only keep partial output");
  abortProbe.ClearAbortExecute();
  failed |= Expect(!abortProbe.GetAbortExecute(), "clear abort should reset abort flag");

  vtkRequestProbeAlgorithm childProgress;
  vtkRequestProbeAlgorithm parentProgress;
  vtkProgressForwarder progressForwarder;
  progressForwarder.SetTarget(&parentProgress);
  progressForwarder.SetRange(0.25, 0.75);
  childProgress.AddObserver(vtkCommand::ProgressEvent, &progressForwarder);
  vtkProgressCollectCommand progressCollector;
  parentProgress.AddObserver(vtkCommand::ProgressEvent, &progressCollector);
  childProgress.UpdateProgress(0.0);
  childProgress.UpdateProgress(0.5);
  childProgress.UpdateProgress(1.0);
  failed |= Expect(progressCollector.Count == 3, "progress forwarder should emit parent progress for each child event");
  failed |= Expect(parentProgress.GetProgress() == 0.75, "progress forwarder should map child completion to parent range end");
  failed |= Expect(progressCollector.LastProgress == 0.75, "observer should receive forwarded parent progress value");

  vtkRequestProbeAlgorithm childError;
  vtkRequestProbeAlgorithm parentError;
  vtkErrorForwarder errorForwarder;
  errorForwarder.SetTarget(&parentError);
  childError.AddObserver(vtkCommand::ErrorEvent, &errorForwarder);
  vtkErrorCollectCommand errorCollector;
  parentError.AddObserver(vtkCommand::ErrorEvent, &errorCollector);
  childError.ReportError("child reader failed");
  failed |= Expect(parentError.HasError(), "error forwarder should set parent error flag");
  failed |= Expect(std::string(parentError.GetLastError()) == "child reader failed", "error forwarder should copy child error message");
  failed |= Expect(errorCollector.Count == 1, "parent should emit forwarded error event");
  failed |= Expect(errorCollector.LastMessage == "child reader failed", "application observer should receive forwarded error message");

  vtkRequestProbeAlgorithm cacheProbe;
  vtkPipelineCacheInspector cacheInspector;
  cacheInspector.Inspect(&cacheProbe);
  failed |= Expect(cacheInspector.GetNeedsExecute(), "new algorithm should need execute because build time is zero");
  failed |= Expect(std::string(cacheInspector.GetReason()) == "algorithm modified", "new algorithm cache reason should be algorithm modified");
  cacheProbe.Update();
  cacheInspector.Inspect(&cacheProbe);
  failed |= Expect(!cacheInspector.GetNeedsExecute(), "updated algorithm should be cache valid");
  failed |= Expect(cacheInspector.GetBuildTime() == cacheProbe.GetBuildTime(), "cache inspector should expose build time");
  cacheProbe.SetDebugName("cache-probe");
  cacheInspector.Inspect(&cacheProbe);
  failed |= Expect(cacheInspector.GetNeedsExecute(), "algorithm Modified should invalidate cache");
  failed |= Expect(cacheInspector.GetAlgorithmMTime() == cacheProbe.GetAlgorithmMTime(), "cache inspector should expose algorithm mtime");

  vtkRequestProbeAlgorithm graphProbe;
  graphProbe.Update();
  vtkExecutiveDebugGraph executiveGraph;
  const std::string graphText = executiveGraph.Dump(graphProbe.GetExecutive());
  failed |= Expect(graphText.find("REQUEST_INFORMATION") != std::string::npos, "executive graph should include information request");
  failed |= Expect(graphText.find("REQUEST_UPDATE_EXTENT") != std::string::npos, "executive graph should include update extent request");
  failed |= Expect(graphText.find("REQUEST_DATA") != std::string::npos, "executive graph should include data request");
  failed |= Expect(graphText.find("REQUEST_INFORMATION -> REQUEST_UPDATE_EXTENT") != std::string::npos, "executive graph should include first request edge");
  failed |= Expect(graphText.find("REQUEST_UPDATE_EXTENT -> REQUEST_DATA") != std::string::npos, "executive graph should include second request edge");

  vtkRequestProbeAlgorithm profileProbe;
  vtkPipelineProfiler profiler;
  profiler.ProfileUpdate(&profileProbe);
  failed |= Expect(profiler.GetExecutionCount() == 1, "profiler should record one profiled update");
  failed |= Expect(profiler.GetTotalElapsedSeconds() >= 0.0, "profiler should expose total elapsed seconds");
  failed |= Expect(profiler.GetLastElapsedSeconds() >= 0.0, "profiler should expose last elapsed seconds");
  profiler.ProfileUpdate(&profileProbe);
  failed |= Expect(profiler.GetExecutionCount() == 2, "profiler should accumulate profiled updates");
  failed |= Expect(profiler.GetProfiledAlgorithm() == &profileProbe, "profiler should remember profiled algorithm");

  vtkInformationDebugDump informationDump;
  const vtkPipelineRequest* updateExtentRequest = requestExecutive->GetRequest(1);
  const std::string informationText = informationDump.Dump(updateExtentRequest->GetInformation());
  failed |= Expect(informationText.find("request-name = REQUEST_UPDATE_EXTENT") != std::string::npos, "information dump should include request name");
  failed |= Expect(informationText.find("update-extent = [0, 5, 0, 6, 0, 7]") != std::string::npos, "information dump should include update extent");

  vtkPipelineCaseStudy caseStudy;
  caseStudy.BuildSphereNormalsPipeline();
  failed |= Expect(caseStudy.GetSource() != 0, "case study should expose source");
  failed |= Expect(caseStudy.GetFilter() != 0, "case study should expose filter");
  failed |= Expect(caseStudy.GetMapper() != 0, "case study should expose mapper");
  failed |= Expect(caseStudy.GetFilter()->GetInputConnection(0, 0) == caseStudy.GetSource()->GetOutputPort(), "case study should connect source to filter");
  failed |= Expect(caseStudy.GetMapper()->GetInputConnection() == caseStudy.GetFilter()->GetOutputPort(), "case study should connect filter to mapper");
  caseStudy.Update();
  failed |= Expect(caseStudy.GetOutput()->GetNumberOfPoints() == 26, "case study sphere should produce expected point count");
  failed |= Expect(caseStudy.GetOutput()->GetNumberOfTriangles() == 48, "case study sphere should produce expected triangle count");

  vtkPipelineOverview overview;
  const std::string pipelineText = overview.Describe();
  failed |= Expect(pipelineText.find("Algorithm") != std::string::npos, "overview should mention algorithm");
  failed |= Expect(pipelineText.find("Executive") != std::string::npos, "overview should mention executive");
  failed |= Expect(pipelineText.find("Information") != std::string::npos, "overview should mention information");
  failed |= Expect(pipelineText.find("Request") != std::string::npos, "overview should mention request");
  failed |= Expect(pipelineText.find("Mapper") != std::string::npos, "overview should mention mapper");

  vtkAreaPicker areaPicker;
  failed |= Expect(!areaPicker.HasArea(), "new area picker should not have an active area");
  failed |= Expect(!areaPicker.SetArea(10, 20, -4, 8), "area picker should reject negative width");
  failed |= Expect(areaPicker.SetArea(10, 20, 30, 40), "area picker should accept positive rectangle");
  failed |= Expect(areaPicker.HasArea(), "area picker should report active area");
  failed |= Expect(areaPicker.ContainsScreenPoint(10, 20), "area picker should include min corner");
  failed |= Expect(areaPicker.ContainsScreenPoint(40, 60), "area picker should include max corner");
  failed |= Expect(!areaPicker.ContainsScreenPoint(41, 60), "area picker should reject x outside area");
  failed |= Expect(!areaPicker.ContainsScreenPoint(10, 61), "area picker should reject y outside area");
  vtkActor pickedA;
  vtkActor pickedB;
  failed |= Expect(areaPicker.AddActorIfInside(&pickedA, 15, 25), "area picker should add actor inside rectangle");
  failed |= Expect(!areaPicker.AddActorIfInside(&pickedB, 80, 25), "area picker should reject actor outside rectangle");
  failed |= Expect(areaPicker.GetNumberOfPickedActors() == 1, "area picker should record picked actor count");
  failed |= Expect(areaPicker.GetPickedActor(0) == &pickedA, "area picker should keep picked actor pointer");
  areaPicker.ClearSelection();
  failed |= Expect(areaPicker.GetNumberOfPickedActors() == 0, "area picker should clear picked actors");

  vtkSelectionFrustum frustum;
  failed |= Expect(!frustum.IsValid(), "new selection frustum should be invalid");
  failed |= Expect(frustum.BuildFromNormalizedRectangle(-0.5, -0.25, 0.5, 0.25, 1.0, 10.0), "frustum should build from normalized rectangle");
  failed |= Expect(frustum.IsValid(), "built selection frustum should be valid");
  failed |= Expect(frustum.GetNumberOfCorners() == 8, "selection frustum should expose eight corners");
  failed |= Expect(frustum.GetCorner(0).x == -0.5 && frustum.GetCorner(0).z == -1.0, "first frustum corner should be near lower left");
  failed |= Expect(frustum.GetCorner(3).x == 0.5 && frustum.GetCorner(3).z == -1.0, "near upper right corner should use near depth");
  failed |= Expect(frustum.GetCorner(4).x == -5.0 && frustum.GetCorner(4).z == -10.0, "far lower left corner should scale by far depth");
  failed |= Expect(!frustum.BuildFromNormalizedRectangle(0.5, -0.25, -0.5, 0.25, 1.0, 10.0), "frustum should reject inverted x range");

  vtkHardwareSelector resultSelector;
  resultSelector.SetArea(100, 200, 2, 2);
  resultSelector.PrepareSelectionBuffer();
  resultSelector.RenderId(42);
  resultSelector.SelectPixel(1, 0);
  vtkHardwarePickResult pickResult;
  failed |= Expect(pickResult.Capture(&resultSelector), "pick result should capture valid hardware selector result");
  failed |= Expect(pickResult.GetId() == 42, "pick result should store selected id");
  failed |= Expect(pickResult.GetScreenX() == 101, "pick result should store absolute x");
  failed |= Expect(pickResult.GetScreenY() == 200, "pick result should store absolute y");
  failed |= Expect(pickResult.IsValid(), "pick result should report valid selection");
  pickResult.Clear();
  failed |= Expect(!pickResult.IsValid(), "clear should invalidate pick result");

  vtkSelectionNode selectionNode;
  failed |= Expect(selectionNode.GetFieldType() == vtkSelectionNode::ActorSelection, "new selection node should default to actor field");
  failed |= Expect(selectionNode.GetContentType() == vtkSelectionNode::HardwareIdSelection, "new selection node should default to hardware id content");
  failed |= Expect(selectionNode.GetNumberOfIds() == 0, "new selection node should start empty");
  selectionNode.SetFieldType(vtkSelectionNode::CellSelection);
  selectionNode.AddId(7);
  selectionNode.AddId(11);
  failed |= Expect(selectionNode.GetFieldType() == vtkSelectionNode::CellSelection, "selection node should store field type");
  failed |= Expect(selectionNode.GetNumberOfIds() == 2, "selection node should store ids");
  failed |= Expect(selectionNode.GetId(0) == 7 && selectionNode.GetId(1) == 11, "selection node should preserve id order");
  selectionNode.SetContentType(vtkSelectionNode::PointIdSelection);
  failed |= Expect(selectionNode.GetContentType() == vtkSelectionNode::PointIdSelection, "selection node should store content type");
  selectionNode.ClearIds();
  failed |= Expect(selectionNode.GetNumberOfIds() == 0, "selection node should clear ids");

  vtkSelection selection;
  failed |= Expect(selection.GetNumberOfNodes() == 0, "new selection should be empty");
  vtkSelectionNode actorNode;
  actorNode.AddId(3);
  vtkSelectionNode cellNode;
  cellNode.SetFieldType(vtkSelectionNode::CellSelection);
  cellNode.SetContentType(vtkSelectionNode::CellIdSelection);
  cellNode.AddId(9);
  selection.AddNode(actorNode);
  selection.AddNode(cellNode);
  failed |= Expect(selection.GetNumberOfNodes() == 2, "selection should store multiple nodes");
  failed |= Expect(selection.GetNode(0)->GetId(0) == 3, "selection should preserve first node ids");
  failed |= Expect(selection.GetNode(1)->GetFieldType() == vtkSelectionNode::CellSelection, "selection should preserve second node field");
  failed |= Expect(selection.GetNode(2) == 0, "selection should return null for out of range node");
  selection.Clear();
  failed |= Expect(selection.GetNumberOfNodes() == 0, "selection clear should remove all nodes");

  vtkSelection highlightSelection;
  vtkSelectionNode highlightCells;
  highlightCells.SetFieldType(vtkSelectionNode::CellSelection);
  highlightCells.SetContentType(vtkSelectionNode::CellIdSelection);
  highlightCells.AddId(2);
  highlightCells.AddId(5);
  vtkSelectionNode highlightPoints;
  highlightPoints.SetFieldType(vtkSelectionNode::PointSelection);
  highlightPoints.SetContentType(vtkSelectionNode::PointIdSelection);
  highlightPoints.AddId(9);
  highlightSelection.AddNode(highlightCells);
  highlightSelection.AddNode(highlightPoints);
  vtkPolyDataMapper highlightMapper;
  highlightMapper.SetSelection(&highlightSelection);
  failed |= Expect(highlightMapper.GetNumberOfHighlightedCells() == 2, "mapper should count highlighted cells");
  failed |= Expect(highlightMapper.GetNumberOfHighlightedPoints() == 1, "mapper should count highlighted points");
  failed |= Expect(highlightMapper.IsCellHighlighted(5), "mapper should report highlighted cell id");
  failed |= Expect(!highlightMapper.IsCellHighlighted(4), "mapper should reject non-highlighted cell id");
  failed |= Expect(highlightMapper.IsPointHighlighted(9), "mapper should report highlighted point id");
  highlightMapper.ClearSelection();
  failed |= Expect(highlightMapper.GetNumberOfHighlightedCells() == 0, "mapper should clear highlighted cells");

  vtkInteractorStyleRubberBandPick rubberBand;
  failed |= Expect(!rubberBand.GetIsDragging(), "rubber band style should start idle");
  rubberBand.OnLeftButtonDown(10, 20);
  failed |= Expect(rubberBand.GetIsDragging(), "left button down should start rubber band drag");
  rubberBand.OnMouseMove(40, 60);
  failed |= Expect(rubberBand.GetCurrentX() == 40 && rubberBand.GetCurrentY() == 60, "mouse move should update current drag point");
  rubberBand.OnLeftButtonUp(40, 60);
  failed |= Expect(!rubberBand.GetIsDragging(), "left button up should finish rubber band drag");
  failed |= Expect(rubberBand.GetAreaPicker()->HasArea(), "rubber band release should create area picker rectangle");
  failed |= Expect(rubberBand.GetAreaPicker()->ContainsScreenPoint(10, 20), "rubber band area should include drag start");
  failed |= Expect(rubberBand.GetAreaPicker()->ContainsScreenPoint(40, 60), "rubber band area should include drag end");

  vtkInteractorStyleTrackballActor actorStyle;
  failed |= Expect(!actorStyle.GetIsDragging(), "trackball actor style should start idle");
  actorStyle.OnLeftButtonDown(5, 7);
  failed |= Expect(!actorStyle.GetIsDragging(), "trackball actor style without actor should not drag");

  vtkActor dragActor;
  actorStyle.SetActor(&dragActor);
  failed |= Expect(actorStyle.GetActor() == &dragActor, "trackball actor style should store actor");
  actorStyle.OnLeftButtonDown(10, 20);
  failed |= Expect(actorStyle.GetIsDragging(), "trackball actor style should start drag with actor");
  actorStyle.OnMouseMove(14, 17);
  vtkVec3 movedPoint = dragActor.GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0));
  failed |= Expect(movedPoint.x == 4.0, "trackball actor style should translate actor by mouse dx");
  failed |= Expect(movedPoint.y == -3.0, "trackball actor style should translate actor by mouse dy");
  failed |= Expect(movedPoint.z == 0.0, "trackball actor style should keep z unchanged");
  failed |= Expect(actorStyle.GetLastX() == 14 && actorStyle.GetLastY() == 17, "trackball actor style should update last mouse point");
  actorStyle.OnLeftButtonUp(14, 17);
  failed |= Expect(!actorStyle.GetIsDragging(), "trackball actor style should stop drag on button up");

  vtkInteractorStyleRubberBandPick switchRubberBand;
  vtkInteractorStyleTrackballActor switchActorStyle;
  vtkActor switchActor;
  switchActorStyle.SetActor(&switchActor);
  vtkInteractorStyleSwitch styleSwitch;
  styleSwitch.SetRubberBandPickStyle(&switchRubberBand);
  styleSwitch.SetTrackballActorStyle(&switchActorStyle);
  failed |= Expect(styleSwitch.GetActiveStyle() == vtkInteractorStyleSwitch::NoStyle, "style switch should start without active style");

  styleSwitch.SetActiveStyle(vtkInteractorStyleSwitch::RubberBandPickStyle);
  failed |= Expect(styleSwitch.GetActiveStyle() == vtkInteractorStyleSwitch::RubberBandPickStyle, "style switch should store rubber band active style");
  styleSwitch.OnLeftButtonDown(2, 3);
  styleSwitch.OnMouseMove(12, 13);
  styleSwitch.OnLeftButtonUp(12, 13);
  failed |= Expect(switchRubberBand.GetAreaPicker()->HasArea(), "style switch should route events to rubber band style");
  failed |= Expect(!switchActorStyle.GetIsDragging(), "inactive actor style should not receive rubber band drag");

  styleSwitch.SetActiveStyle(vtkInteractorStyleSwitch::TrackballActorStyle);
  styleSwitch.OnLeftButtonDown(20, 30);
  styleSwitch.OnMouseMove(25, 34);
  styleSwitch.OnLeftButtonUp(25, 34);
  vtkVec3 switchedActorPoint = switchActor.GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0));
  failed |= Expect(switchedActorPoint.x == 5.0, "style switch should route mouse dx to actor style");
  failed |= Expect(switchedActorPoint.y == 4.0, "style switch should route mouse dy to actor style");

  vtkWidgetRepresentation representation;
  failed |= Expect(representation.GetVisibility(), "widget representation should start visible");
  representation.SetBounds(-1.0, 1.0, -2.0, 2.0, -3.0, 3.0);
  failed |= Expect(representation.GetBounds().IsValid(), "widget representation should store valid bounds");
  failed |= Expect(representation.GetBounds().GetMax().z == 3.0, "widget representation should expose stored z max");
  representation.Translate(2.0, 3.0, 0.0);
  failed |= Expect(representation.GetTranslation().x == 2.0, "widget representation should accumulate x translation");
  failed |= Expect(representation.GetTranslation().y == 3.0, "widget representation should accumulate y translation");

  vtkBoxWidget representedBox;
  vtkWidgetRepresentation boxRepresentation;
  representedBox.SetRepresentation(&boxRepresentation);
  representedBox.SetEnabled(true);
  representedBox.HandleEvent(vtkInteractorEventRouter::LeftButtonPress, 3, 4);
  representedBox.HandleEvent(vtkInteractorEventRouter::MouseMove, 8, 10);
  representedBox.HandleEvent(vtkInteractorEventRouter::LeftButtonRelease, 8, 10);
  failed |= Expect(representedBox.GetRepresentation() == &boxRepresentation, "box widget should store representation");
  failed |= Expect(boxRepresentation.GetTranslation().x == 5.0, "box widget should move representation by mouse dx");
  failed |= Expect(boxRepresentation.GetTranslation().y == 6.0, "box widget should move representation by mouse dy");

  vtkHandleWidget handleWidget;
  failed |= Expect(!handleWidget.GetDragging(), "handle widget should start idle");
  handleWidget.SetPosition(1.0, 2.0, 3.0);
  vtkVec3 handlePosition = handleWidget.GetPosition();
  failed |= Expect(handlePosition.x == 1.0 && handlePosition.y == 2.0 && handlePosition.z == 3.0, "handle widget should store position");

  vtkWidgetRepresentation handleRepresentation;
  handleWidget.SetRepresentation(&handleRepresentation);
  handleWidget.SetEnabled(true);
  handleWidget.HandleEvent(vtkInteractorEventRouter::LeftButtonPress, 10, 20);
  failed |= Expect(handleWidget.GetDragging(), "handle widget should drag after left button press");
  handleWidget.HandleEvent(vtkInteractorEventRouter::MouseMove, 14, 18);
  handleWidget.HandleEvent(vtkInteractorEventRouter::LeftButtonRelease, 14, 18);
  vtkVec3 movedHandlePosition = handleWidget.GetPosition();
  failed |= Expect(!handleWidget.GetDragging(), "handle widget should stop dragging after release");
  failed |= Expect(movedHandlePosition.x == 5.0, "handle widget should move x by mouse dx");
  failed |= Expect(movedHandlePosition.y == 0.0, "handle widget should move y by mouse dy");
  failed |= Expect(movedHandlePosition.z == 3.0, "handle widget should keep z unchanged");
  failed |= Expect(handleRepresentation.GetTranslation().x == 4.0, "handle widget should move representation x by mouse dx");
  failed |= Expect(handleRepresentation.GetTranslation().y == -2.0, "handle widget should move representation y by mouse dy");

  vtkPlaneWidget planeWidget;
  failed |= Expect(!planeWidget.GetDragging(), "plane widget should start idle");
  planeWidget.SetOrigin(1.0, 2.0, 3.0);
  planeWidget.SetNormal(0.0, 0.0, 1.0);
  failed |= Expect(planeWidget.GetOrigin().x == 1.0 && planeWidget.GetOrigin().y == 2.0, "plane widget should store origin");
  failed |= Expect(planeWidget.GetNormal().z == 1.0, "plane widget should store normal");

  vtkWidgetRepresentation planeRepresentation;
  planeWidget.SetRepresentation(&planeRepresentation);
  planeWidget.SetEnabled(true);
  planeWidget.HandleEvent(vtkInteractorEventRouter::LeftButtonPress, 6, 8);
  failed |= Expect(planeWidget.GetDragging(), "plane widget should drag after left button press");
  planeWidget.HandleEvent(vtkInteractorEventRouter::MouseMove, 9, 13);
  planeWidget.HandleEvent(vtkInteractorEventRouter::LeftButtonRelease, 9, 13);
  failed |= Expect(!planeWidget.GetDragging(), "plane widget should stop dragging after release");
  failed |= Expect(planeWidget.GetOrigin().x == 4.0, "plane widget should translate origin x by mouse dx");
  failed |= Expect(planeWidget.GetOrigin().y == 7.0, "plane widget should translate origin y by mouse dy");
  failed |= Expect(planeWidget.GetOrigin().z == 3.0, "plane widget should keep origin z unchanged");
  failed |= Expect(planeRepresentation.GetTranslation().x == 3.0, "plane widget should move representation x by mouse dx");
  failed |= Expect(planeRepresentation.GetTranslation().y == 5.0, "plane widget should move representation y by mouse dy");

  vtkPolyData clipInput;
  const int cp0 = clipInput.AddPoint(-1.0, 0.0, 0.0);
  const int cp1 = clipInput.AddPoint(-1.0, 1.0, 0.0);
  const int cp2 = clipInput.AddPoint(-1.0, 0.0, 1.0);
  const int cp3 = clipInput.AddPoint(2.0, 0.0, 0.0);
  const int cp4 = clipInput.AddPoint(2.0, 1.0, 0.0);
  const int cp5 = clipInput.AddPoint(2.0, 0.0, 1.0);
  clipInput.AddTriangle(cp0, cp1, cp2);
  clipInput.AddTriangle(cp3, cp4, cp5);

  vtkPlaneWidget clipWidget;
  clipWidget.SetOrigin(0.0, 0.0, 0.0);
  clipWidget.SetNormal(1.0, 0.0, 0.0);
  vtkClipPolyData clipperFromWidget;
  clipperFromWidget.SetInputData(&clipInput);
  vtkClipPlaneWidgetConnector clipConnector;
  clipConnector.SetPlaneWidget(&clipWidget);
  clipConnector.SetClipper(&clipperFromWidget);
  failed |= Expect(clipConnector.UpdateClipPlane(), "clip connector should update clipper from widget");
  clipperFromWidget.Update();
  failed |= Expect(clipperFromWidget.GetOutput()->GetNumberOfTriangles() == 1, "clip connector should keep triangles on positive side of widget plane");

  clipWidget.SetOrigin(3.0, 0.0, 0.0);
  failed |= Expect(clipConnector.UpdateClipPlane(), "clip connector should update after widget origin changes");
  clipperFromWidget.Update();
  failed |= Expect(clipperFromWidget.GetOutput()->GetNumberOfTriangles() == 0, "moving widget plane past input should clip all triangles");
  clipConnector.SetPlaneWidget(0);
  failed |= Expect(!clipConnector.UpdateClipPlane(), "clip connector without widget should fail update");

  vtkLookupTable scalarBarLut;
  scalarBarLut.SetTableRange(0.0, 10.0);
  scalarBarLut.SetColorRange(0.0, 0.0, 1.0, 1.0, 0.0, 0.0);
  vtkScalarBarActor scalarBar;
  failed |= Expect(scalarBar.GetNumberOfColorSegments() == 0, "new scalar bar should start without color segments");
  scalarBar.SetLookupTable(&scalarBarLut);
  scalarBar.SetTitle("Temperature");
  scalarBar.SetNumberOfLabels(3);
  scalarBar.BuildColorSegments(5);
  failed |= Expect(scalarBar.GetLookupTable() == &scalarBarLut, "scalar bar should store lookup table");
  failed |= Expect(std::string(scalarBar.GetTitle()) == "Temperature", "scalar bar should store title");
  failed |= Expect(scalarBar.GetNumberOfLabels() == 3, "scalar bar should store label count");
  failed |= Expect(scalarBar.GetNumberOfColorSegments() == 5, "scalar bar should build requested color segments");
  failed |= Expect(scalarBar.GetColorSegmentValue(0) == 0.0, "scalar bar first segment should use range minimum");
  failed |= Expect(scalarBar.GetColorSegmentValue(4) == 10.0, "scalar bar last segment should use range maximum");
  failed |= Expect(scalarBar.GetColorSegment(0).z == 1.0, "scalar bar first color should come from low LUT color");
  failed |= Expect(scalarBar.GetColorSegment(4).x == 1.0, "scalar bar last color should come from high LUT color");
  scalarBar.Render();
  failed |= Expect(scalarBar.GetRenderCount() == 1, "scalar bar actor should behave as a renderable prop");

  vtkTextActor textActor;
  failed |= Expect(std::string(textActor.GetText()) == "", "new text actor should start with empty text");
  failed |= Expect(textActor.GetPositionX() == 0 && textActor.GetPositionY() == 0, "new text actor should start at screen origin");
  textActor.SetText("Frame 1");
  textActor.SetPosition(12, 24);
  textActor.SetColor(0.2, 0.8, 1.0);
  textActor.SetFontSize(18);
  failed |= Expect(std::string(textActor.GetText()) == "Frame 1", "text actor should store text");
  failed |= Expect(textActor.GetPositionX() == 12 && textActor.GetPositionY() == 24, "text actor should store display position");
  failed |= Expect(textActor.GetColor().x == 0.2 && textActor.GetColor().y == 0.8, "text actor should store text color");
  failed |= Expect(textActor.GetFontSize() == 18, "text actor should store font size");
  failed |= Expect(textActor.IsA("vtkTextActor"), "text actor should report its type");
  textActor.Render();
  failed |= Expect(textActor.GetRenderCount() == 1, "text actor should behave as a renderable prop");

  vtkCornerAnnotation cornerAnnotation;
  failed |= Expect(cornerAnnotation.GetNumberOfCorners() == 4, "corner annotation should expose four corners");
  cornerAnnotation.SetText(vtkCornerAnnotation::LowerLeft, "LL");
  cornerAnnotation.SetText(vtkCornerAnnotation::LowerRight, "LR");
  cornerAnnotation.SetText(vtkCornerAnnotation::UpperLeft, "UL");
  cornerAnnotation.SetText(vtkCornerAnnotation::UpperRight, "UR");
  failed |= Expect(std::string(cornerAnnotation.GetText(vtkCornerAnnotation::LowerLeft)) == "LL", "corner annotation should store lower-left text");
  failed |= Expect(std::string(cornerAnnotation.GetText(vtkCornerAnnotation::UpperRight)) == "UR", "corner annotation should store upper-right text");
  cornerAnnotation.SetMargin(8);
  cornerAnnotation.UpdateTextPositions(200, 100);
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::LowerLeft)->GetPositionX() == 8, "lower-left text should use left margin");
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::LowerLeft)->GetPositionY() == 8, "lower-left text should use bottom margin");
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::LowerRight)->GetPositionX() == 192, "lower-right text should use right margin");
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::UpperLeft)->GetPositionY() == 92, "upper-left text should use top margin");
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::UpperRight)->GetPositionX() == 192, "upper-right text should use right margin");
  cornerAnnotation.Render();
  failed |= Expect(cornerAnnotation.GetRenderCount() == 1, "corner annotation should behave as a renderable prop");
  failed |= Expect(cornerAnnotation.GetTextActor(vtkCornerAnnotation::LowerLeft)->GetRenderCount() == 1, "corner annotation should render child text actors");

  vtkCameraOrientationWidget orientationWidget;
  failed |= Expect(!orientationWidget.UpdateFromCamera(), "orientation widget without camera should fail update");

  vtkCamera orientationCamera;
  orientationCamera.SetPosition(0.0, -5.0, 0.0);
  orientationCamera.SetFocalPoint(0.0, 0.0, 0.0);
  orientationCamera.SetViewUp(0.0, 0.0, 1.0);
  vtkAxesActor orientationAxes;
  orientationWidget.SetCamera(&orientationCamera);
  orientationWidget.SetAxesActor(&orientationAxes);
  failed |= Expect(orientationWidget.GetCamera() == &orientationCamera, "orientation widget should store camera");
  failed |= Expect(orientationWidget.GetAxesActor() == &orientationAxes, "orientation widget should store axes actor");
  failed |= Expect(orientationWidget.UpdateFromCamera(), "orientation widget should update from camera");
  failed |= Expect(orientationWidget.GetForwardDirection().y == 1.0, "orientation widget forward should follow focal direction");
  failed |= Expect(orientationWidget.GetUpDirection().z == 1.0, "orientation widget up should follow camera view up");
  failed |= Expect(orientationWidget.GetRightDirection().x == 1.0, "orientation widget right should be forward cross up");

  orientationCamera.SetPosition(5.0, 0.0, 0.0);
  orientationCamera.SetFocalPoint(0.0, 0.0, 0.0);
  failed |= Expect(orientationWidget.UpdateFromCamera(), "orientation widget should update after camera moves");
  failed |= Expect(orientationWidget.GetForwardDirection().x == -1.0, "orientation widget should refresh forward direction");

  vtkMeasurementWidget measurement;
  failed |= Expect(measurement.GetDistance() == 0.0, "new measurement should start with zero distance");
  measurement.SetPoint1(0.0, 0.0, 0.0);
  measurement.SetPoint2(3.0, 4.0, 0.0);
  failed |= Expect(measurement.GetPoint1().x == 0.0, "measurement should store first endpoint");
  failed |= Expect(measurement.GetPoint2().x == 3.0, "measurement should store second endpoint");
  failed |= Expect(measurement.GetDistance() == 5.0, "measurement should compute endpoint distance");
  failed |= Expect(measurement.GetLabelActor() != 0, "measurement should expose label actor");
  failed |= Expect(std::string(measurement.GetLabelActor()->GetText()) == "5.00", "measurement label should show formatted distance");
  failed |= Expect(measurement.GetLabelActor()->GetPositionX() == 1, "measurement label x should use endpoint midpoint");
  failed |= Expect(measurement.GetLabelActor()->GetPositionY() == 2, "measurement label y should use endpoint midpoint");

  measurement.MovePoint2(0.0, 0.0, 12.0);
  failed |= Expect(measurement.GetPoint2().z == 12.0, "measurement should move second endpoint");
  failed |= Expect(measurement.GetDistance() == 12.0, "measurement distance should update after moving endpoint");

  vtkInteractionDebugTrace interactionTrace;
  failed |= Expect(interactionTrace.GetNumberOfEvents() == 0, "new interaction trace should start empty");
  interactionTrace.RecordMouseEvent("LeftButtonPress", 10, 20, "vtkInteractorStyleTrackballCamera");
  interactionTrace.RecordMouseEvent("MouseMove", 14, 25, "vtkBoxWidget");
  interactionTrace.RecordKeyEvent("KeyPress", 'r', "vtkInteractorStyleTrackballCamera");
  failed |= Expect(interactionTrace.GetNumberOfEvents() == 3, "interaction trace should record mouse and key events");
  failed |= Expect(std::string(interactionTrace.GetEventName(0)) == "LeftButtonPress", "interaction trace should store event name");
  failed |= Expect(interactionTrace.GetEventX(1) == 14 && interactionTrace.GetEventY(1) == 25, "interaction trace should store mouse position");
  failed |= Expect(interactionTrace.GetEventKey(2) == 'r', "interaction trace should store key value");
  failed |= Expect(std::string(interactionTrace.GetEventTarget(1)) == "vtkBoxWidget", "interaction trace should store handling target");
  failed |= Expect(interactionTrace.BuildSummary().find("MouseMove vtkBoxWidget (14,25)") != std::string::npos, "interaction trace summary should include mouse event");
  interactionTrace.Clear();
  failed |= Expect(interactionTrace.GetNumberOfEvents() == 0, "interaction trace clear should remove events");

  vtkInteractionOverview interactionOverview;
  failed |= Expect(interactionOverview.GetNumberOfLayers() == 5, "interaction overview should expose five interaction layers");
  failed |= Expect(std::string(interactionOverview.GetLayerName(0)) == "RenderWindowInteractor", "interaction overview should start at interactor layer");
  failed |= Expect(std::string(interactionOverview.GetLayerName(1)) == "InteractorStyle", "interaction overview should include style layer");
  failed |= Expect(std::string(interactionOverview.GetLayerName(2)) == "Widget", "interaction overview should include widget layer");
  failed |= Expect(std::string(interactionOverview.GetLayerName(3)) == "Representation", "interaction overview should include representation layer");
  failed |= Expect(std::string(interactionOverview.GetLayerName(4)) == "Selection", "interaction overview should include selection layer");
  failed |= Expect(interactionOverview.GetLayerRole(2).find("优先处理") != std::string::npos, "interaction overview should describe widget role in Chinese");
  failed |= Expect(interactionOverview.BuildSummary().find("InteractorStyle -> Widget") != std::string::npos, "interaction overview summary should show interaction flow");
  failed |= Expect(interactionOverview.BuildSummary().find("Selection") != std::string::npos, "interaction overview summary should mention selection");

  vtkModuleLayoutNotes moduleNotes;
  failed |= Expect(moduleNotes.GetNumberOfModules() == 6, "module layout should expose six teaching modules");
  failed |= Expect(std::string(moduleNotes.GetModuleName(0)) == "CommonCore", "module layout should start with common core");
  failed |= Expect(std::string(moduleNotes.GetVTKDirectory(0)) == "Common/Core", "module layout should map common core to VTK directory");
  failed |= Expect(moduleNotes.GetModuleRole(1).find("数据对象") != std::string::npos, "module layout should describe data model role in Chinese");
  failed |= Expect(std::string(moduleNotes.GetModuleName(3)) == "RenderingOpenGL", "module layout should include OpenGL rendering module");
  failed |= Expect(moduleNotes.BuildSummary().find("RenderingOpenGL -> Rendering/OpenGL") != std::string::npos, "module summary should include rendering mapping");
  failed |= Expect(moduleNotes.BuildSummary().find("Interaction -> Rendering/Core") != std::string::npos, "module summary should include interaction mapping");

  vtkClassHierarchyDumper hierarchy;
  failed |= Expect(hierarchy.GetNumberOfClasses() == 0, "new hierarchy dumper should start empty");
  hierarchy.AddClass("vtkObjectBase", "");
  hierarchy.AddClass("vtkObject", "vtkObjectBase");
  hierarchy.AddClass("vtkProp", "vtkObject");
  hierarchy.AddClass("vtkActor", "vtkProp");
  failed |= Expect(hierarchy.GetNumberOfClasses() == 4, "hierarchy dumper should store class nodes");
  failed |= Expect(std::string(hierarchy.GetClassName(3)) == "vtkActor", "hierarchy dumper should preserve class order");
  failed |= Expect(std::string(hierarchy.GetSuperclassName("vtkActor")) == "vtkProp", "hierarchy dumper should return superclass by class name");
  failed |= Expect(hierarchy.GetDepth("vtkActor") == 3, "hierarchy dumper should compute inheritance depth");
  failed |= Expect(hierarchy.BuildTree().find("vtkObjectBase\n  vtkObject\n    vtkProp\n      vtkActor") != std::string::npos, "hierarchy dumper should build indented tree");
  failed |= Expect(hierarchy.BuildSummary().find("vtkActor -> vtkProp") != std::string::npos, "hierarchy summary should include class edge");

  vtkObjectRegistry registry;
  vtkObjectBase* baseObject = vtkObjectBase::New();
  vtkObject* object = vtkObject::New();
  vtkActor registeredActor;
  failed |= Expect(registry.GetNumberOfObjects() == 0, "new object registry should start empty");
  registry.RegisterObject(baseObject, "vtkObjectBase");
  registry.RegisterObject(object, "vtkObject");
  registry.RegisterObject(&registeredActor, "vtkActor");
  failed |= Expect(registry.GetNumberOfObjects() == 3, "object registry should store live object records");
  failed |= Expect(registry.GetNumberOfObjects("vtkActor") == 1, "object registry should count by class name");
  failed |= Expect(std::string(registry.GetClassName(1)) == "vtkObject", "object registry should preserve class name by slot");
  failed |= Expect(registry.Contains(object), "object registry should find registered pointer");
  failed |= Expect(registry.BuildSummary().find("vtkActor: 1") != std::string::npos, "object registry summary should count actor objects");
  registry.UnRegisterObject(object);
  failed |= Expect(!registry.Contains(object), "object registry should remove unregistered pointer");
  failed |= Expect(registry.GetNumberOfObjects() == 2, "object registry unregister should reduce object count");

  vtkLiveObjectReport liveReport;
  vtkObjectRegistry reportRegistry;
  vtkObjectBase* reportBase = vtkObjectBase::New();
  vtkObject* reportObject = vtkObject::New();
  reportRegistry.RegisterObject(reportBase, "vtkObjectBase");
  reportRegistry.RegisterObject(reportObject, "vtkObject");
  liveReport.SetRegistry(&reportRegistry);
  failed |= Expect(liveReport.GetRegistry() == &reportRegistry, "live object report should store registry");
  failed |= Expect(liveReport.GetLiveObjectCount() == 2, "live object report should count registered objects");
  failed |= Expect(liveReport.HasLiveObjects(), "live object report should detect live objects");
  failed |= Expect(liveReport.BuildReport().find("Live objects: 2") != std::string::npos, "live object report should include total count");
  failed |= Expect(liveReport.BuildReport().find("vtkObject: 1") != std::string::npos, "live object report should include registry class counts");
  failed |= Expect(liveReport.BuildReport().find("WARNING") != std::string::npos, "live object report should warn when objects remain");
  reportRegistry.UnRegisterObject(reportBase);
  reportRegistry.UnRegisterObject(reportObject);
  failed |= Expect(!liveReport.HasLiveObjects(), "live object report should clear warning after registry is empty");
  reportBase->UnRegister();
  reportObject->UnRegister();
  baseObject->UnRegister();
  object->UnRegister();

  vtkRenderResourceReport resourceReport;
  failed |= Expect(resourceReport.GetTotalResourceCount() == 0, "new render resource report should start empty");
  resourceReport.SetBufferCount(3);
  resourceReport.SetVertexArrayCount(2);
  resourceReport.SetTextureCount(4);
  resourceReport.SetShaderProgramCount(5);
  resourceReport.SetFramebufferCount(1);
  failed |= Expect(resourceReport.GetTotalResourceCount() == 15, "resource report should sum all resource categories");
  failed |= Expect(resourceReport.GetBufferCount() == 3, "resource report should expose buffer count");
  failed |= Expect(resourceReport.GetTextureCount() == 4, "resource report should expose texture count");
  failed |= Expect(resourceReport.BuildReport().find("Buffers: 3") != std::string::npos, "resource report should include buffers");
  failed |= Expect(resourceReport.BuildReport().find("ShaderPrograms: 5") != std::string::npos, "resource report should include shader programs");
  failed |= Expect(resourceReport.BuildReport().find("Total: 15") != std::string::npos, "resource report should include total count");

  vtkPipelineInspector pipelineInspector;
  failed |= Expect(pipelineInspector.GetNumberOfNodes() == 0, "new pipeline inspector should start empty");
  pipelineInspector.AddNode("vtkSphereSource", 0, 1);
  pipelineInspector.AddNode("vtkPolyDataNormals", 1, 1);
  pipelineInspector.AddNode("vtkPolyDataMapper", 1, 0);
  pipelineInspector.AddConnection("vtkSphereSource", 0, "vtkPolyDataNormals", 0);
  pipelineInspector.AddConnection("vtkPolyDataNormals", 0, "vtkPolyDataMapper", 0);
  failed |= Expect(pipelineInspector.GetNumberOfNodes() == 3, "pipeline inspector should store nodes");
  failed |= Expect(pipelineInspector.GetNumberOfConnections() == 2, "pipeline inspector should store connections");
  failed |= Expect(std::string(pipelineInspector.GetNodeName(1)) == "vtkPolyDataNormals", "pipeline inspector should preserve node order");
  failed |= Expect(pipelineInspector.GetInputPortCount("vtkPolyDataMapper") == 1, "pipeline inspector should expose input port count");
  failed |= Expect(pipelineInspector.GetOutputPortCount("vtkSphereSource") == 1, "pipeline inspector should expose output port count");
  failed |= Expect(pipelineInspector.BuildReport().find("vtkSphereSource[0] -> vtkPolyDataNormals[0]") != std::string::npos, "pipeline inspector report should include source to filter connection");
  failed |= Expect(pipelineInspector.BuildReport().find("vtkPolyDataMapper inputs=1 outputs=0") != std::string::npos, "pipeline inspector report should include node port counts");

  vtkSceneInspector sceneInspector;
  failed |= Expect(sceneInspector.GetNumberOfRenderers() == 0, "new scene inspector should start without renderers");
  sceneInspector.AddRenderer("main", 2);
  sceneInspector.AddActor("main", "surface", "vtkOpenGLPolyDataMapper", "vtkPolyData");
  sceneInspector.AddActor("main", "axes", "vtkPolyDataMapper", "vtkAxesActorData");
  failed |= Expect(sceneInspector.GetNumberOfRenderers() == 1, "scene inspector should count renderers");
  failed |= Expect(sceneInspector.GetNumberOfActors("main") == 2, "scene inspector should count actors per renderer");
  failed |= Expect(std::string(sceneInspector.GetRendererName(0)) == "main", "scene inspector should expose renderer name");
  failed |= Expect(std::string(sceneInspector.GetActorName("main", 1)) == "axes", "scene inspector should expose actor name by renderer");
  failed |= Expect(sceneInspector.BuildReport().find("Renderer main layer=2") != std::string::npos, "scene inspector report should include renderer layer");
  failed |= Expect(sceneInspector.BuildReport().find("surface mapper=vtkOpenGLPolyDataMapper data=vtkPolyData") != std::string::npos, "scene inspector report should include actor mapper and data");

  vtkProperty editableProperty;
  vtkPropertyEditorLite propertyEditor;
  failed |= Expect(!propertyEditor.Apply(), "property editor without property should fail apply");
  propertyEditor.SetProperty(&editableProperty);
  propertyEditor.SetColor(0.25, 0.5, 0.75);
  propertyEditor.SetLineWidth(3.0);
  propertyEditor.SetPointSize(5.0);
  propertyEditor.SetRepresentation(vtkProperty::Wireframe);
  failed |= Expect(propertyEditor.GetProperty() == &editableProperty, "property editor should store target property");
  failed |= Expect(propertyEditor.Apply(), "property editor should apply values to property");
  failed |= Expect(editableProperty.GetColor().x == 0.25 && editableProperty.GetColor().z == 0.75, "property editor should update color");
  failed |= Expect(editableProperty.GetLineWidth() == 3.0, "property editor should update line width");
  failed |= Expect(editableProperty.GetPointSize() == 5.0, "property editor should update point size");
  failed |= Expect(editableProperty.GetRepresentation() == vtkProperty::Wireframe, "property editor should update representation");

  vtkCamera editedCamera;
  vtkCameraControlPanelLite cameraPanel;
  failed |= Expect(!cameraPanel.Apply(), "camera control panel without camera should fail apply");
  cameraPanel.SetCamera(&editedCamera);
  cameraPanel.SetPosition(1.0, 2.0, 3.0);
  cameraPanel.SetFocalPoint(4.0, 5.0, 6.0);
  cameraPanel.SetViewUp(0.0, 0.0, 1.0);
  cameraPanel.SetParallelProjection(true);
  cameraPanel.SetParallelScale(7.0);
  cameraPanel.SetClippingRange(0.5, 50.0);
  failed |= Expect(cameraPanel.GetCamera() == &editedCamera, "camera control panel should store target camera");
  failed |= Expect(cameraPanel.Apply(), "camera control panel should apply values to camera");
  failed |= Expect(editedCamera.GetPosition().x == 1.0 && editedCamera.GetPosition().z == 3.0, "camera control panel should update position");
  failed |= Expect(editedCamera.GetFocalPoint().y == 5.0, "camera control panel should update focal point");
  failed |= Expect(editedCamera.GetViewUp().z == 1.0, "camera control panel should update view up");
  failed |= Expect(editedCamera.GetParallelProjection(), "camera control panel should update projection mode");
  failed |= Expect(editedCamera.GetParallelScale() == 7.0, "camera control panel should update parallel scale");
  double nearPlane = 0.0;
  double farPlane = 0.0;
  editedCamera.GetClippingRange(nearPlane, farPlane);
  failed |= Expect(nearPlane == 0.5 && farPlane == 50.0, "camera control panel should update clipping range");

  vtkMiniViewer consoleViewer;
  vtkMiniConsoleCommands console;
  failed |= Expect(!console.Execute(0, "color 1 0 0"), "console without viewer should reject commands");
  failed |= Expect(console.Execute(&consoleViewer, "color 0.1 0.2 0.3"), "console should accept actor color command");
  failed |= Expect(consoleViewer.GetActor()->GetProperty()->GetColor().x == 0.1, "console should update actor color");
  failed |= Expect(console.Execute(&consoleViewer, "line_width 4"), "console should accept line width command");
  failed |= Expect(consoleViewer.GetActor()->GetProperty()->GetLineWidth() == 4.0, "console should update line width");
  failed |= Expect(console.Execute(&consoleViewer, "representation wireframe"), "console should accept representation command");
  failed |= Expect(consoleViewer.GetActor()->GetProperty()->GetRepresentation() == vtkProperty::Wireframe, "console should update representation");
  failed |= Expect(console.Execute(&consoleViewer, "camera_position 7 8 9"), "console should accept camera position command");
  failed |= Expect(consoleViewer.GetRenderer()->GetActiveCamera()->GetPosition().y == 8.0, "console should update camera position");
  failed |= Expect(console.Execute(&consoleViewer, "camera_parallel on"), "console should accept camera projection command");
  failed |= Expect(consoleViewer.GetRenderer()->GetActiveCamera()->GetParallelProjection(), "console should update camera projection");
  failed |= Expect(!console.Execute(&consoleViewer, "unknown_command"), "console should reject unknown commands");
  failed |= Expect(std::string(console.GetLastCommand()) == "unknown_command", "console should remember last command name");

  {
    std::ofstream script("stage191_scene.txt");
    script << "# simple scripted scene\n";
    script << "\n";
    script << "color 0.4 0.5 0.6\n";
    script << "line_width 6\n";
    script << "representation points\n";
    script << "camera_position 2 3 4\n";
    script << "camera_parallel off\n";
  }

  vtkMiniViewer scriptedViewer;
  vtkScriptedSceneFile scriptedScene;
  failed |= Expect(!scriptedScene.Load(&scriptedViewer, "missing_stage191_scene.txt"), "scripted scene should fail for missing file");
  failed |= Expect(scriptedScene.Load(&scriptedViewer, "stage191_scene.txt"), "scripted scene should load command file");
  failed |= Expect(scriptedScene.GetExecutedCommandCount() == 5, "scripted scene should count executed commands");
  failed |= Expect(scriptedScene.GetFailedCommandCount() == 0, "scripted scene should count failed commands");
  failed |= Expect(scriptedViewer.GetActor()->GetProperty()->GetColor().z == 0.6, "scripted scene should update actor color");
  failed |= Expect(scriptedViewer.GetActor()->GetProperty()->GetLineWidth() == 6.0, "scripted scene should update line width");
  failed |= Expect(scriptedViewer.GetActor()->GetProperty()->GetRepresentation() == vtkProperty::Points, "scripted scene should update representation");
  failed |= Expect(scriptedViewer.GetRenderer()->GetActiveCamera()->GetPosition().z == 4.0, "scripted scene should update camera position");
  failed |= Expect(!scriptedViewer.GetRenderer()->GetActiveCamera()->GetParallelProjection(), "scripted scene should update projection mode");

  vtkImageBuffer baselineImage;
  vtkImageBuffer testImage;
  baselineImage.Allocate(2, 2, 4);
  testImage.Allocate(2, 2, 4);
  baselineImage.SetPixelComponent(0, 0, 0, 10);
  baselineImage.SetPixelComponent(1, 0, 0, 20);
  testImage.SetPixelComponent(0, 0, 0, 10);
  testImage.SetPixelComponent(1, 0, 0, 20);

  vtkRegressionImageTestLite imageTest;
  failed |= Expect(imageTest.Compare(&baselineImage, &testImage), "identical regression images should pass");
  failed |= Expect(imageTest.GetDifferentPixelCount() == 0, "identical regression images should have no different pixels");
  failed |= Expect(imageTest.GetMaximumDifference() == 0, "identical regression images should have zero maximum difference");

  testImage.SetPixelComponent(1, 0, 0, 23);
  imageTest.SetPixelTolerance(1);
  imageTest.SetComponentTolerance(5);
  failed |= Expect(imageTest.Compare(&baselineImage, &testImage), "regression image should pass within tolerance");
  failed |= Expect(imageTest.GetDifferentPixelCount() == 1, "regression image should count different pixels");
  failed |= Expect(imageTest.GetMaximumDifference() == 3, "regression image should report maximum component difference");

  imageTest.SetComponentTolerance(2);
  failed |= Expect(!imageTest.Compare(&baselineImage, &testImage), "regression image should fail above component tolerance");
  vtkImageBuffer wrongSizeImage;
  wrongSizeImage.Allocate(3, 2, 4);
  failed |= Expect(!imageTest.Compare(&baselineImage, &wrongSizeImage), "regression image should fail for mismatched dimensions");

  vtkPolyData goldenData;
  goldenData.AddPoint(0.0, 0.0, 0.0);
  goldenData.AddPoint(1.0, 2.0, 3.0);
  goldenData.AddPoint(2.0, 0.0, 0.0);
  goldenData.AddTriangle(0, 1, 2);

  vtkGoldenDataTest goldenTest;
  vtkGoldenDataTest::Summary goldenSummary = goldenTest.Capture(&goldenData);
  failed |= Expect(goldenSummary.NumberOfPoints == 3, "golden data should capture point count");
  failed |= Expect(goldenSummary.NumberOfCells == 1, "golden data should capture cell count");
  failed |= Expect(goldenSummary.BoundsMax.z == 3.0, "golden data should capture bounds");
  failed |= Expect(goldenTest.Compare(goldenSummary, &goldenData), "golden data should match identical data");
  failed |= Expect(std::string(goldenTest.GetLastFailureReason()) == "", "golden data should keep empty failure reason on match");

  vtkPolyData shiftedData;
  shiftedData.AddPoint(0.0, 0.0, 0.0);
  shiftedData.AddPoint(1.0, 2.0, 3.002);
  shiftedData.AddPoint(2.0, 0.0, 0.0);
  shiftedData.AddTriangle(0, 1, 2);
  goldenTest.SetBoundsTolerance(0.01);
  failed |= Expect(goldenTest.Compare(goldenSummary, &shiftedData), "golden data should accept bounds inside tolerance");
  goldenTest.SetBoundsTolerance(0.0001);
  failed |= Expect(!goldenTest.Compare(goldenSummary, &shiftedData), "golden data should reject bounds outside tolerance");
  failed |= Expect(std::string(goldenTest.GetLastFailureReason()) == "bounds", "golden data should report bounds mismatch");

  vtkPolyData wrongCellData;
  wrongCellData.AddPoint(0.0, 0.0, 0.0);
  wrongCellData.AddPoint(1.0, 0.0, 0.0);
  wrongCellData.AddLine(0, 1);
  failed |= Expect(!goldenTest.Compare(goldenSummary, &wrongCellData), "golden data should reject cell count mismatch");
  failed |= Expect(std::string(goldenTest.GetLastFailureReason()) == "points", "golden data should report first mismatched category");

  vtkPerformanceCounter performance;
  failed |= Expect(performance.GetFrameCount() == 0, "performance counter should start without frames");
  performance.BeginFrame();
  performance.RecordDrawCall();
  performance.RecordDrawCall();
  performance.RecordBufferUpload(128);
  performance.RecordPipelineUpdate();
  performance.EndFrame();
  performance.BeginFrame();
  performance.RecordDrawCall();
  performance.RecordBufferUpload(64);
  performance.EndFrame();
  failed |= Expect(performance.GetFrameCount() == 2, "performance counter should count frames");
  failed |= Expect(performance.GetDrawCallCount() == 3, "performance counter should count draw calls");
  failed |= Expect(performance.GetBufferUploadCount() == 2, "performance counter should count buffer uploads");
  failed |= Expect(performance.GetUploadedByteCount() == 192, "performance counter should sum uploaded bytes");
  failed |= Expect(performance.GetPipelineUpdateCount() == 1, "performance counter should count pipeline updates");
  failed |= Expect(performance.GetAverageDrawCallsPerFrame() == 1.5, "performance counter should compute average draw calls");
  failed |= Expect(performance.BuildSummary().find("frames=2") != std::string::npos, "performance counter summary should include frames");
  failed |= Expect(performance.BuildSummary().find("uploads=2") != std::string::npos, "performance counter summary should include uploads");
  performance.Reset();
  failed |= Expect(performance.GetFrameCount() == 0 && performance.GetDrawCallCount() == 0, "performance counter reset should clear counters");

  vtkSourceMap sourceMap;
  failed |= Expect(sourceMap.GetNumberOfEntries() >= 6, "source map should include core reading entries");
  failed |= Expect(sourceMap.HasClass("vtkRenderer"), "source map should contain vtkRenderer");
  failed |= Expect(std::string(sourceMap.GetModule("vtkRenderer")) == "Rendering", "source map should map renderer module");
  failed |= Expect(std::string(sourceMap.GetHeaderPath("vtkRenderer")) == "Rendering/vtkRenderer.h", "source map should map renderer header");
  failed |= Expect(std::string(sourceMap.GetImplementationPath("vtkOpenGLPolyDataMapper")) == "Rendering/vtkOpenGLPolyDataMapper.cxx", "source map should map OpenGL mapper implementation");
  failed |= Expect(std::string(sourceMap.GetRole("vtkRenderWindow")).find("窗口") != std::string::npos, "source map should describe render window role in Chinese");
  failed |= Expect(sourceMap.GetNumberOfEntriesInModule("Rendering") >= 4, "source map should count rendering entries");
  failed |= Expect(sourceMap.BuildModuleSummary("Rendering").find("vtkRenderer -> Rendering/vtkRenderer.cxx") != std::string::npos, "source map summary should include renderer source");
  failed |= Expect(!sourceMap.HasClass("vtkMissingClass"), "source map should reject missing class");

  vtkOpenGLSourceReadingGuide openglGuide;
  failed |= Expect(openglGuide.GetNumberOfSteps() >= 5, "OpenGL reading guide should include core steps");
  failed |= Expect(std::string(openglGuide.GetStepTitle(0)).find("窗口") != std::string::npos, "OpenGL reading guide should start from window context");
  failed |= Expect(std::string(openglGuide.GetClassName(0)) == "vtkWin32OpenGLRenderWindow", "OpenGL reading guide should begin with Win32 OpenGL window");
  failed |= Expect(std::string(openglGuide.GetSourcePath(2)) == "Rendering/vtkOpenGLPolyDataMapper.cxx", "OpenGL reading guide should include OpenGL mapper source");
  failed |= Expect(std::string(openglGuide.GetReadingGoal(3)).find("shader") != std::string::npos, "OpenGL reading guide should explain shader reading goal");
  failed |= Expect(openglGuide.BuildSummary().find("vtkOpenGLPolyDataMapper") != std::string::npos, "OpenGL reading guide summary should mention mapper");
  failed |= Expect(openglGuide.BuildSummary().find("draw call") != std::string::npos, "OpenGL reading guide summary should mention draw call");

  vtkPipelineSourceReadingGuide pipelineGuide;
  failed |= Expect(pipelineGuide.GetNumberOfSteps() >= 6, "pipeline reading guide should include core steps");
  failed |= Expect(std::string(pipelineGuide.GetStepTitle(0)).find("Algorithm") != std::string::npos, "pipeline reading guide should start from algorithm");
  failed |= Expect(std::string(pipelineGuide.GetClassName(0)) == "vtkAlgorithm", "pipeline reading guide should begin with vtkAlgorithm");
  failed |= Expect(std::string(pipelineGuide.GetSourcePath(1)) == "Filtering/vtkExecutive.cxx", "pipeline reading guide should include executive source");
  failed |= Expect(std::string(pipelineGuide.GetReadingGoal(2)).find("REQUEST_DATA") != std::string::npos, "pipeline reading guide should mention request phases");
  failed |= Expect(pipelineGuide.BuildSummary().find("vtkInformation") != std::string::npos, "pipeline reading guide summary should mention information");
  failed |= Expect(pipelineGuide.BuildSummary().find("mapper pull") != std::string::npos, "pipeline reading guide summary should mention mapper pull");

  vtkObjectModelReadingGuide objectGuide;
  failed |= Expect(objectGuide.GetNumberOfSteps() >= 5, "object model reading guide should include core steps");
  failed |= Expect(std::string(objectGuide.GetClassName(0)) == "vtkObjectBase", "object model reading guide should start with vtkObjectBase");
  failed |= Expect(std::string(objectGuide.GetSourcePath(0)) == "Common/vtkObjectBase.cxx", "object model reading guide should include object base source");
  failed |= Expect(std::string(objectGuide.GetReadingGoal(1)).find("observer") != std::string::npos, "object model reading guide should mention observer");
  failed |= Expect(std::string(objectGuide.GetClassName(2)) == "vtkObjectFactory", "object model reading guide should include factory");
  failed |= Expect(objectGuide.BuildSummary().find("factory") != std::string::npos, "object model reading guide summary should mention factory");
  failed |= Expect(objectGuide.BuildSummary().find("vtkCallbackCommand") != std::string::npos, "object model reading guide summary should mention callback command");

  vtkMiniVTKArchitectureBook architectureBook;
  failed |= Expect(architectureBook.GetNumberOfChapters() >= 8, "architecture book should include core architecture chapters");
  failed |= Expect(std::string(architectureBook.GetChapterTitle(0)).find("对象模型") != std::string::npos, "architecture book should start from object model");
  failed |= Expect(architectureBook.HasChapter("OpenGL 封装"), "architecture book should contain OpenGL chapter");
  failed |= Expect(std::string(architectureBook.GetStageRange("Pipeline")) == "stage61-stage89", "architecture book should map pipeline stages");
  failed |= Expect(std::string(architectureBook.GetChapterSummary("Rendering")).find("Renderer") != std::string::npos, "architecture book should describe rendering chapter");
  failed |= Expect(architectureBook.BuildTableOfContents().find("源码阅读") != std::string::npos, "architecture book TOC should include source reading");
  failed |= Expect(architectureBook.BuildTableOfContents().find("stage195-stage198") != std::string::npos, "architecture book TOC should include source reading stage range");

  vtkMiniVTKFinalOverview finalOverview;
  failed |= Expect(finalOverview.GetCompletedStageCount() == 200, "final overview should report 200 completed stages");
  failed |= Expect(std::string(finalOverview.GetMainGoal()).find("精简") != std::string::npos, "final overview should describe MiniVTK goal in Chinese");
  failed |= Expect(finalOverview.GetNumberOfVolumes() >= 4, "final overview should group stages into volumes");
  failed |= Expect(std::string(finalOverview.GetVolumeStageRange(0)) == "stage01-stage60", "final overview should expose first volume stage range");
  failed |= Expect(std::string(finalOverview.GetVolumeTitle(3)).find("源码阅读") != std::string::npos, "final overview should include source reading volume");
  failed |= Expect(finalOverview.GetNumberOfFutureDirections() >= 4, "final overview should list future directions");
  failed |= Expect(std::string(finalOverview.GetFutureDirection(0)).find("VTK 5.10.1") != std::string::npos, "final overview should recommend VTK source reading");
  failed |= Expect(finalOverview.BuildSummary().find("stage181-stage200") != std::string::npos, "final overview summary should include final stage range");
  failed |= Expect(finalOverview.BuildSummary().find("后续专题") != std::string::npos, "final overview summary should include future topics");

  return failed;
}
