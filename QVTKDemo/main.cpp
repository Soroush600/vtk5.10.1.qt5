#include <QApplication>
#include <QMainWindow>

#include <QVTKWidget.h>

#include <vtkActor.h>
#include <vtkAxesActor.h>
#include <vtkCamera.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>

int main(int argc, char* argv[])
{
  QApplication app(argc, argv);

  QMainWindow window;
  window.setWindowTitle("QVTKWidget Qt5 Demo");
  window.resize(900, 650);

  QVTKWidget* vtkWidget = new QVTKWidget(&window);
  window.setCentralWidget(vtkWidget);

  vtkSmartPointer<vtkSphereSource> sphere =
    vtkSmartPointer<vtkSphereSource>::New();
  sphere->SetThetaResolution(64);
  sphere->SetPhiResolution(32);
  sphere->SetRadius(1.0);

  vtkSmartPointer<vtkPolyDataMapper> mapper =
    vtkSmartPointer<vtkPolyDataMapper>::New();
  mapper->SetInputConnection(sphere->GetOutputPort());

  vtkSmartPointer<vtkActor> actor =
    vtkSmartPointer<vtkActor>::New();
  actor->SetMapper(mapper);
  actor->GetProperty()->SetColor(0.1, 0.55, 0.9);

  vtkSmartPointer<vtkRenderer> renderer =
    vtkSmartPointer<vtkRenderer>::New();
  renderer->SetBackground(0.08, 0.09, 0.11);
  renderer->AddActor(actor);
  renderer->ResetCamera();
  renderer->GetActiveCamera()->Azimuth(35);
  renderer->GetActiveCamera()->Elevation(25);
  renderer->ResetCameraClippingRange();

  vtkWidget->GetRenderWindow()->AddRenderer(renderer);

  vtkSmartPointer<vtkAxesActor> axes =
    vtkSmartPointer<vtkAxesActor>::New();
  vtkSmartPointer<vtkOrientationMarkerWidget> marker =
    vtkSmartPointer<vtkOrientationMarkerWidget>::New();
  marker->SetOrientationMarker(axes);
  marker->SetInteractor(vtkWidget->GetInteractor());
  marker->SetViewport(0.0, 0.0, 0.25, 0.25);
  marker->SetEnabled(1);
  marker->InteractiveOff();

  window.show();
  vtkWidget->GetRenderWindow()->Render();

  return app.exec();
}
