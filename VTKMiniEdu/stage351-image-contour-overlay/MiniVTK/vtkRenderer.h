#pragma once

#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkLight.h"
#include "vtkPropCollection.h"
#include "vtkRenderPass.h"
#include "vtkRenderState.h"

#include <cmath>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkRenderer
{
public:
  vtkRenderer()
    : RenderPass(0),
      SelectedActor(0),
      FrameCounter(0),
      Layer(0),
      LastRenderOrder(-1),
      ViewportXMin(0.0),
      ViewportYMin(0.0),
      ViewportXMax(1.0),
      ViewportYMax(1.0),
      LastViewportX(0),
      LastViewportY(0),
      LastViewportWidth(0),
      LastViewportHeight(0)
  {
  }

  void AddActor(vtkActor* actor)
  {
    this->Actors.push_back(actor);
    this->ViewProps.AddItem(actor);
  }
  int GetNumberOfActors() const { return static_cast<int>(this->Actors.size()); }
  vtkActor* GetActor(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Actors.size()))
    {
      return 0;
    }
    return this->Actors[static_cast<size_t>(index)];
  }

  vtkCamera* GetActiveCamera() { return &this->Camera; }
  vtkPropCollection* GetViewProps() { return &this->ViewProps; }
  void SetLayer(int layer) { this->Layer = layer; }
  int GetLayer() const { return this->Layer; }
  int GetLastRenderOrder() const { return this->LastRenderOrder; }
  void SetViewport(double xMin, double yMin, double xMax, double yMax)
  {
    this->ViewportXMin = xMin;
    this->ViewportYMin = yMin;
    this->ViewportXMax = xMax;
    this->ViewportYMax = yMax;
  }

  void GetViewport(double viewport[4]) const
  {
    viewport[0] = this->ViewportXMin;
    viewport[1] = this->ViewportYMin;
    viewport[2] = this->ViewportXMax;
    viewport[3] = this->ViewportYMax;
  }

  void SetLastViewportPixels(int x, int y, int width, int height)
  {
    this->LastViewportX = x;
    this->LastViewportY = y;
    this->LastViewportWidth = width;
    this->LastViewportHeight = height;
  }

  int GetLastViewportX() const { return this->LastViewportX; }
  int GetLastViewportY() const { return this->LastViewportY; }
  int GetLastViewportWidth() const { return this->LastViewportWidth; }
  int GetLastViewportHeight() const { return this->LastViewportHeight; }
  void SetRenderPass(vtkRenderPass* pass) { this->RenderPass = pass; }
  vtkRenderPass* GetRenderPass() const { return this->RenderPass; }
  vtkRenderState* GetLastRenderState() { return &this->LastRenderState; }

  void SetSelectedActor(vtkActor* actor)
  {
    if (this->SelectedActor == actor)
    {
      if (this->SelectedActor)
      {
        this->SelectedActor->SetSelected(true);
      }
      return;
    }
    if (this->SelectedActor)
    {
      this->SelectedActor->SetSelected(false);
    }
    this->SelectedActor = actor;
    if (this->SelectedActor)
    {
      this->SelectedActor->SetSelected(true);
    }
  }

  vtkActor* GetSelectedActor() const
  {
    return this->SelectedActor;
  }

  void ClearSelection()
  {
    this->SetSelectedActor(0);
  }

  void AddLight(vtkLight* light) { this->Lights.push_back(light); }
  int GetNumberOfLights() const { return static_cast<int>(this->Lights.size()); }
  vtkLight* GetLight(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Lights.size()))
    {
      return 0;
    }
    return this->Lights[static_cast<size_t>(index)];
  }

  vtkBoundingBox ComputeVisiblePropBounds()
  {
    vtkBoundingBox bounds;
    for (size_t i = 0; i < this->Actors.size(); ++i)
    {
      if (this->Actors[i] && this->Actors[i]->GetVisibility())
      {
        bounds.AddBox(this->Actors[i]->GetBounds());
      }
    }
    return bounds;
  }

  void ResetCamera()
  {
    const vtkBoundingBox bounds = this->ComputeVisiblePropBounds();
    if (!bounds.IsValid())
    {
      return;
    }

    const vtkVec3 minPoint = bounds.GetMin();
    const vtkVec3 maxPoint = bounds.GetMax();
    const vtkVec3 center = bounds.GetCenter();
    const vtkVec3 diagonal = vtkSubtract(maxPoint, minPoint);
    double radius = vtkLength(diagonal) * 0.5;
    if (radius <= 0.0)
    {
      radius = 1.0;
    }

    double distance = radius;
    if (this->Camera.GetParallelProjection())
    {
      double viewHeight = maxPoint.z - minPoint.z;
      const double viewWidth = maxPoint.x - minPoint.x;
      if (viewWidth > viewHeight)
      {
        viewHeight = viewWidth;
      }
      if (viewHeight <= 0.0)
      {
        viewHeight = 2.0;
      }
      this->Camera.SetParallelScale(viewHeight * 0.5 * 1.2);
      distance = radius * 3.0;
    }
    else
    {
      const double radians = this->Camera.GetViewAngle() * 3.14159265358979323846 / 180.0;
      distance = radius / std::tan(radians * 0.5);
    }
    this->Camera.SetFocalPoint(center.x, center.y, center.z);
    this->Camera.SetPosition(center.x, center.y - distance, center.z);
    this->Camera.SetViewUp(0.0, 0.0, 1.0);
    this->ResetCameraClippingRange();
  }

  void ResetCameraClippingRange()
  {
    const vtkBoundingBox bounds = this->ComputeVisiblePropBounds();
    if (!bounds.IsValid())
    {
      return;
    }

    const vtkVec3 minPoint = bounds.GetMin();
    const vtkVec3 maxPoint = bounds.GetMax();
    const vtkVec3 position = this->Camera.GetPosition();
    const vtkVec3 direction = vtkNormalize(vtkSubtract(this->Camera.GetFocalPoint(), position));
    double minDistance = 0.0;
    double maxDistance = 0.0;
    bool initialized = false;

    for (int ix = 0; ix < 2; ++ix)
    {
      for (int iy = 0; iy < 2; ++iy)
      {
        for (int iz = 0; iz < 2; ++iz)
        {
          const vtkVec3 corner = vtkMakeVec3(
            ix == 0 ? minPoint.x : maxPoint.x,
            iy == 0 ? minPoint.y : maxPoint.y,
            iz == 0 ? minPoint.z : maxPoint.z);
          const double distance = vtkDot(vtkSubtract(corner, position), direction);
          if (!initialized)
          {
            minDistance = distance;
            maxDistance = distance;
            initialized = true;
          }
          else
          {
            if (distance < minDistance) minDistance = distance;
            if (distance > maxDistance) maxDistance = distance;
          }
        }
      }
    }

    const vtkVec3 size = vtkSubtract(maxPoint, minPoint);
    double padding = size.x;
    if (size.y > padding) padding = size.y;
    if (size.z > padding) padding = size.z;
    if (padding <= 0.0)
    {
      padding = 1.0;
    }

    double nearPlane = minDistance - padding;
    double farPlane = maxDistance + padding;
    if (nearPlane < 0.01)
    {
      nearPlane = 0.01;
    }
    if (farPlane <= nearPlane)
    {
      farPlane = nearPlane + padding;
    }
    this->Camera.SetClippingRange(nearPlane, farPlane);
  }

  void Render()
  {
    this->RenderWithOrder(this->LastRenderOrder);
  }

  void RenderWithOrder(int order)
  {
    ++this->FrameCounter;
    this->LastRenderOrder = order;
    this->LastRenderState.SetRenderer(this);
    this->LastRenderState.SetCamera(&this->Camera);
    this->LastRenderState.SetFrameId(this->FrameCounter);
#ifdef _WIN32
    this->ApplyLights();
#endif
    if (this->RenderPass)
    {
      this->RenderPass->Render(this);
      return;
    }
    this->RenderActors();
  }

  void RenderActors()
  {
    for (size_t i = 0; i < this->Actors.size(); ++i)
    {
      if (this->Actors[i] && this->Actors[i]->GetVisibility())
      {
        this->Actors[i]->Render();
      }
    }
  }

private:
#ifdef _WIN32
  void ApplyLights()
  {
    glEnable(GL_LIGHTING);
    for (int i = 0; i < 8; ++i)
    {
      glDisable(static_cast<GLenum>(GL_LIGHT0 + i));
    }

    const size_t count = this->Lights.size() < 8 ? this->Lights.size() : 8;
    for (size_t i = 0; i < count; ++i)
    {
      vtkLight* light = this->Lights[i];
      if (!light)
      {
        continue;
      }
      const GLenum glLight = static_cast<GLenum>(GL_LIGHT0 + i);
      const vtkVec3 position = light->GetPosition();
      const vtkVec3 color = light->GetColor();
      const GLfloat glPosition[4] = {
        static_cast<GLfloat>(position.x),
        static_cast<GLfloat>(position.y),
        static_cast<GLfloat>(position.z),
        1.0f
      };
      const GLfloat glDiffuse[4] = {
        static_cast<GLfloat>(color.x * light->GetIntensity()),
        static_cast<GLfloat>(color.y * light->GetIntensity()),
        static_cast<GLfloat>(color.z * light->GetIntensity()),
        1.0f
      };
      glEnable(glLight);
      glLightfv(glLight, GL_POSITION, glPosition);
      glLightfv(glLight, GL_DIFFUSE, glDiffuse);
      glLightfv(glLight, GL_SPECULAR, glDiffuse);
    }
  }
#endif

  std::vector<vtkActor*> Actors;
  vtkPropCollection ViewProps;
  std::vector<vtkLight*> Lights;
  vtkCamera Camera;
  vtkRenderPass* RenderPass;
  vtkActor* SelectedActor;
  vtkRenderState LastRenderState;
  unsigned long FrameCounter;
  int Layer;
  int LastRenderOrder;
  double ViewportXMin;
  double ViewportYMin;
  double ViewportXMax;
  double ViewportYMax;
  int LastViewportX;
  int LastViewportY;
  int LastViewportWidth;
  int LastViewportHeight;
};

inline void vtkRenderPass::Render(vtkRenderer* renderer)
{
  ++this->RenderCount;
  this->LastActorCount = renderer ? renderer->GetNumberOfActors() : 0;
  if (renderer)
  {
    renderer->RenderActors();
  }
}
