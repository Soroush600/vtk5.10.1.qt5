#pragma once

#include "vtkPolyData.h"

class vtkSphereSource
{
public:
  vtkSphereSource()
    : Radius(1.0), ThetaResolution(16), PhiResolution(8)
  {
  }

  void SetRadius(double radius) { this->Radius = radius; }
  void SetThetaResolution(int value) { this->ThetaResolution = value < 3 ? 3 : value; }
  void SetPhiResolution(int value) { this->PhiResolution = value < 3 ? 3 : value; }

  void Update()
  {
    this->Output.Clear();

    const int north = this->Output.AddPoint(0.0, 0.0, this->Radius);
    const double pi = 3.14159265358979323846;

    for (int phi = 1; phi < this->PhiResolution; ++phi)
    {
      const double p = pi * static_cast<double>(phi) / static_cast<double>(this->PhiResolution);
      const double z = this->Radius * std::cos(p);
      const double r = this->Radius * std::sin(p);
      for (int theta = 0; theta < this->ThetaResolution; ++theta)
      {
        const double t = 2.0 * pi * static_cast<double>(theta) / static_cast<double>(this->ThetaResolution);
        this->Output.AddPoint(r * std::cos(t), r * std::sin(t), z);
      }
    }

    const int south = this->Output.AddPoint(0.0, 0.0, -this->Radius);

    for (int theta = 0; theta < this->ThetaResolution; ++theta)
    {
      this->Output.AddTriangle(north, this->RingIndex(0, theta), this->RingIndex(0, theta + 1));
    }

    for (int phi = 0; phi < this->PhiResolution - 2; ++phi)
    {
      for (int theta = 0; theta < this->ThetaResolution; ++theta)
      {
        const int a = this->RingIndex(phi, theta);
        const int b = this->RingIndex(phi + 1, theta);
        const int c = this->RingIndex(phi + 1, theta + 1);
        const int d = this->RingIndex(phi, theta + 1);
        this->Output.AddTriangle(a, b, c);
        this->Output.AddTriangle(a, c, d);
      }
    }

    const int lastRing = this->PhiResolution - 2;
    for (int theta = 0; theta < this->ThetaResolution; ++theta)
    {
      this->Output.AddTriangle(this->RingIndex(lastRing, theta + 1), this->RingIndex(lastRing, theta), south);
    }
  }

  vtkPolyData* GetOutput() { return &this->Output; }

private:
  int RingIndex(int ring, int theta) const
  {
    const int wrapped = (theta % this->ThetaResolution + this->ThetaResolution) % this->ThetaResolution;
    return 1 + ring * this->ThetaResolution + wrapped;
  }

  double Radius;
  int ThetaResolution;
  int PhiResolution;
  vtkPolyData Output;
};

