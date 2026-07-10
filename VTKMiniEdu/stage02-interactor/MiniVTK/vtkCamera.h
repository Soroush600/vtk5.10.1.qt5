#pragma once

class vtkCamera
{
public:
  vtkCamera() : AzimuthAngle(0.0), ElevationAngle(20.0), DistanceValue(6.0) {}

  void Azimuth(double degrees) { this->AzimuthAngle += degrees; }
  void Elevation(double degrees) { this->ElevationAngle += degrees; }
  void Dolly(double factor)
  {
    if (factor > 0.0)
    {
      this->DistanceValue /= factor;
    }
  }

  double GetAzimuth() const { return this->AzimuthAngle; }
  double GetElevation() const { return this->ElevationAngle; }
  double GetDistance() const { return this->DistanceValue; }

private:
  double AzimuthAngle;
  double ElevationAngle;
  double DistanceValue;
};

