#pragma once

#include "vtkInteractorStyleTrackballCamera.h"

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#endif

class vtkWin32OpenGLRenderWindow
{
public:
  vtkWin32OpenGLRenderWindow()
    : Renderer(0), Style(0)
#ifdef _WIN32
    , Instance(0), Window(0), DeviceContext(0), GLContext(0)
#endif
  {
  }

  void AddRenderer(vtkRenderer* renderer) { this->Renderer = renderer; }
  void SetInteractorStyle(vtkInteractorStyleTrackballCamera* style) { this->Style = style; }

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
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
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
#ifdef _WIN32
    if (!this->DeviceContext)
    {
      return;
    }
    RECT rect;
    GetClientRect(this->Window, &rect);
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    glViewport(0, 0, width, height);
    glClearColor(0.08f, 0.09f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const double aspect = height == 0 ? 1.0 : static_cast<double>(width) / static_cast<double>(height);
    gluPerspective(35.0, aspect, 0.1, 100.0);

    vtkCamera* camera = this->Renderer ? this->Renderer->GetActiveCamera() : 0;
    const double az = camera ? camera->GetAzimuth() * 3.14159265358979323846 / 180.0 : 0.0;
    const double el = camera ? camera->GetElevation() * 3.14159265358979323846 / 180.0 : 0.3;
    const double distance = camera ? camera->GetDistance() : 6.0;
    const double x = distance * std::cos(el) * std::sin(az);
    const double y = -distance * std::cos(el) * std::cos(az);
    const double z = distance * std::sin(el);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(x, y, z, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

    if (this->Renderer)
    {
      this->Renderer->Render();
    }
    SwapBuffers(this->DeviceContext);
#endif
  }

private:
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
        self->Style->OnLeftButtonDown(GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        return 0;
      }
      if (msg == WM_LBUTTONUP)
      {
        self->Style->OnLeftButtonUp(GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        return 0;
      }
      if (msg == WM_MOUSEMOVE)
      {
        self->Style->OnMouseMove(GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        self->Render();
        return 0;
      }
      if (msg == WM_MOUSEWHEEL)
      {
        if (GET_WHEEL_DELTA_WPARAM(wparam) > 0)
        {
          self->Style->OnMouseWheelForward();
        }
        else
        {
          self->Style->OnMouseWheelBackward();
        }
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

  vtkRenderer* Renderer;
  vtkInteractorStyleTrackballCamera* Style;
#ifdef _WIN32
  HINSTANCE Instance;
  HWND Window;
  HDC DeviceContext;
  HGLRC GLContext;
#endif
};
