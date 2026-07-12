#pragma once

#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkInteractorEventRouter.h"
#include "vtkWidget.h"
#include "vtkRenderWindow.h"

#include <algorithm>
#include <cmath>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#endif

class vtkWin32OpenGLRenderWindow : public vtkRenderWindow
{
public:
  static vtkWin32OpenGLRenderWindow* New()
  {
    return new vtkWin32OpenGLRenderWindow();
  }

  vtkWin32OpenGLRenderWindow()
    : Style(0),
      LastWindowWidth(800),
      LastWindowHeight(600),
      PixelRatioX(1.0),
      PixelRatioY(1.0)
#ifdef _WIN32
    , Instance(0), Window(0), DeviceContext(0), GLContext(0)
#endif
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkWin32OpenGLRenderWindow") ||
      this->vtkRenderWindow::IsA(typeName);
  }

  void AddRenderer(vtkRenderer* renderer)
  {
    this->Renderers.push_back(renderer);
  }

  int GetNumberOfRenderers() const
  {
    return static_cast<int>(this->Renderers.size());
  }

  vtkRenderer* GetRenderer(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Renderers.size()))
    {
      return 0;
    }
    return this->Renderers[static_cast<size_t>(index)];
  }

  void SetSizeForTesting(int width, int height)
  {
    this->LastWindowWidth = width;
    this->LastWindowHeight = height;
  }

  void SetPixelRatioForTesting(double xRatio, double yRatio)
  {
    this->PixelRatioX = xRatio > 0.0 ? xRatio : 1.0;
    this->PixelRatioY = yRatio > 0.0 ? yRatio : 1.0;
  }

  int GetWindowWidth() const
  {
    return this->LastWindowWidth;
  }

  int GetWindowHeight() const
  {
    return this->LastWindowHeight;
  }

  int GetFramebufferWidth() const
  {
    return this->ScaleToFramebuffer(this->LastWindowWidth, this->PixelRatioX);
  }

  int GetFramebufferHeight() const
  {
    return this->ScaleToFramebuffer(this->LastWindowHeight, this->PixelRatioY);
  }

  vtkRenderTimer* GetRenderTimer()
  {
    return &this->Timer;
  }

  void SetInteractorStyle(vtkInteractorStyleTrackballCamera* style)
  {
    this->Style = style;
    this->EventRouter.SetInteractorStyle(style);
  }

  bool Create(int width, int height, const char* title)
  {
#ifdef _WIN32
    this->Instance = GetModuleHandleA(0);
    WNDCLASSA wc = {};
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = vtkWin32OpenGLRenderWindow::WindowProc;
    wc.hInstance = this->Instance;
    wc.lpszClassName = "MiniVTKStage2Window";
    RegisterClassA(&wc);
    this->Window = CreateWindowA(wc.lpszClassName, title, WS_OVERLAPPEDWINDOW | WS_VISIBLE,
      CW_USEDEFAULT, CW_USEDEFAULT, width, height, 0, 0, this->Instance, this);
    if (!this->Window)
    {
      return false;
    }
    this->DeviceContext = GetDC(this->Window);
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;
    const int format = ChoosePixelFormat(this->DeviceContext, &pfd);
    SetPixelFormat(this->DeviceContext, format, &pfd);
    this->GLContext = wglCreateContext(this->DeviceContext);
    wglMakeCurrent(this->DeviceContext, this->GLContext);
    glEnable(GL_DEPTH_TEST);
    return true;
#else
    (void)width;
    (void)height;
    (void)title;
    return false;
#endif
  }

  int Start()
  {
#ifdef _WIN32
    MSG msg;
    while (GetMessageA(&msg, 0, 0, 0) > 0)
    {
      TranslateMessage(&msg);
      DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
#else
    return 1;
#endif
  }

  void Render()
  {
    this->Timer.StartFrame();
    std::vector<vtkRenderer*> sortedRenderers = this->GetRenderersInLayerOrder();
#ifdef _WIN32
    if (!this->DeviceContext)
    {
      this->RenderSortedRenderers(sortedRenderers);
      this->Timer.EndFrame();
      return;
    }
    RECT rect;
    GetClientRect(this->Window, &rect);
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    this->LastWindowWidth = width;
    this->LastWindowHeight = height;
    const int framebufferWidth = this->GetFramebufferWidth();
    const int framebufferHeight = this->GetFramebufferHeight();
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glClearColor(0.08f, 0.09f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const double aspect = framebufferHeight == 0 ? 1.0 :
      static_cast<double>(framebufferWidth) / static_cast<double>(framebufferHeight);
    vtkRenderer* firstRenderer = sortedRenderers.empty() ? 0 : sortedRenderers[0];
    vtkCamera* camera = firstRenderer ? firstRenderer->GetActiveCamera() : 0;
    double nearPlane = 0.1;
    double farPlane = 100.0;
    double viewAngle = 35.0;
    double parallelScale = 1.0;
    bool parallelProjection = false;
    if (camera)
    {
      camera->GetClippingRange(nearPlane, farPlane);
      viewAngle = camera->GetViewAngle();
      parallelProjection = camera->GetParallelProjection();
      parallelScale = camera->GetParallelScale();
    }
    if (parallelProjection)
    {
      glOrtho(-parallelScale * aspect, parallelScale * aspect,
        -parallelScale, parallelScale, nearPlane, farPlane);
    }
    else
    {
      gluPerspective(viewAngle, aspect, nearPlane, farPlane);
    }

    const vtkVec3 position = camera ? camera->GetPosition() : vtkMakeVec3(0.0, -6.0, 2.0);
    const vtkVec3 focalPoint = camera ? camera->GetFocalPoint() : vtkMakeVec3(0.0, 0.0, 0.0);
    const vtkVec3 viewUp = camera ? camera->GetViewUp() : vtkMakeVec3(0.0, 0.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(position.x, position.y, position.z,
      focalPoint.x, focalPoint.y, focalPoint.z,
      viewUp.x, viewUp.y, viewUp.z);

    this->RenderSortedRenderers(sortedRenderers);
    this->InvokeEvent(2);
    SwapBuffers(this->DeviceContext);
#else
    this->RenderSortedRenderers(sortedRenderers);
#endif
    this->Timer.EndFrame();
  }

private:
  std::vector<vtkRenderer*> GetRenderersInLayerOrder() const
  {
    std::vector<vtkRenderer*> sorted = this->Renderers;
    std::stable_sort(sorted.begin(), sorted.end(), vtkWin32OpenGLRenderWindow::CompareRendererLayer);
    return sorted;
  }

  static bool CompareRendererLayer(vtkRenderer* a, vtkRenderer* b)
  {
    const int aLayer = a ? a->GetLayer() : 0;
    const int bLayer = b ? b->GetLayer() : 0;
    return aLayer < bLayer;
  }

  void RenderSortedRenderers(const std::vector<vtkRenderer*>& sortedRenderers)
  {
    for (size_t i = 0; i < sortedRenderers.size(); ++i)
    {
      if (sortedRenderers[i])
      {
        this->ApplyRendererViewport(sortedRenderers[i]);
        sortedRenderers[i]->RenderWithOrder(static_cast<int>(i));
      }
    }
  }

  void ApplyRendererViewport(vtkRenderer* renderer)
  {
    double viewport[4];
    renderer->GetViewport(viewport);
    const int framebufferWidth = this->GetFramebufferWidth();
    const int framebufferHeight = this->GetFramebufferHeight();
    const int x = static_cast<int>(viewport[0] * framebufferWidth);
    const int y = static_cast<int>(viewport[1] * framebufferHeight);
    const int width = static_cast<int>((viewport[2] - viewport[0]) * framebufferWidth);
    const int height = static_cast<int>((viewport[3] - viewport[1]) * framebufferHeight);
    renderer->SetLastViewportPixels(x, y, width, height);
#ifdef _WIN32
    if (this->DeviceContext)
    {
      glViewport(x, y, width, height);
    }
#endif
  }

#ifdef _WIN32
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
  {
    vtkWin32OpenGLRenderWindow* self = 0;
    if (msg == WM_NCCREATE)
    {
      CREATESTRUCTA* cs = reinterpret_cast<CREATESTRUCTA*>(lparam);
      self = reinterpret_cast<vtkWin32OpenGLRenderWindow*>(cs->lpCreateParams);
      SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else
    {
      self = reinterpret_cast<vtkWin32OpenGLRenderWindow*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
    }

    if (self && self->Style)
    {
      if (msg == WM_LBUTTONDOWN)
      {
        self->EventRouter.RouteMouseButton(vtkInteractorEventRouter::LeftButtonPress,
          GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        return 0;
      }
      if (msg == WM_LBUTTONUP)
      {
        self->EventRouter.RouteMouseButton(vtkInteractorEventRouter::LeftButtonRelease,
          GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        return 0;
      }
      if (msg == WM_MOUSEMOVE)
      {
        self->EventRouter.RouteMouseMove(GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        self->Render();
        return 0;
      }
      if (msg == WM_MOUSEWHEEL)
      {
        self->EventRouter.RouteMouseWheel(GET_WHEEL_DELTA_WPARAM(wparam));
        self->Render();
        return 0;
      }
    }
    if (msg == WM_PAINT && self)
    {
      self->Render();
      ValidateRect(hwnd, 0);
      return 0;
    }
    if (msg == WM_CLOSE)
    {
      DestroyWindow(hwnd);
      return 0;
    }
    if (msg == WM_DESTROY)
    {
      PostQuitMessage(0);
      return 0;
    }
    return DefWindowProcA(hwnd, msg, wparam, lparam);
  }
#endif

  int ScaleToFramebuffer(int logicalSize, double ratio) const
  {
    if (logicalSize <= 0)
    {
      return 0;
    }
    return static_cast<int>(std::floor(static_cast<double>(logicalSize) * ratio + 0.5));
  }

  std::vector<vtkRenderer*> Renderers;
  vtkInteractorStyleTrackballCamera* Style;
  vtkInteractorEventRouter EventRouter;
  vtkRenderTimer Timer;
  int LastWindowWidth;
  int LastWindowHeight;
  double PixelRatioX;
  double PixelRatioY;
#ifdef _WIN32
  HINSTANCE Instance;
  HWND Window;
  HDC DeviceContext;
  HGLRC GLContext;
#endif
};

inline vtkRenderWindow* vtkRenderWindow::New()
{
  return vtkWin32OpenGLRenderWindow::New();
}
