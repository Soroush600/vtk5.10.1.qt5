#pragma once

#include <cstddef>
#include <vector>

class vtkOpenGLBufferObject
{
public:
  vtkOpenGLBufferObject()
    : NumberOfComponents(0),
      NumberOfTuples(0),
      UploadCount(0)
  {
  }

  void Upload(const double* values, int numberOfTuples, int numberOfComponents)
  {
    if (!values || numberOfTuples <= 0 || numberOfComponents <= 0)
    {
      this->Release();
      return;
    }

    const int count = numberOfTuples * numberOfComponents;
    std::vector<double> newData;
    newData.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
    {
      newData.push_back(values[i]);
    }

    if (this->NumberOfTuples == numberOfTuples &&
      this->NumberOfComponents == numberOfComponents &&
      this->Data == newData)
    {
      return;
    }

    this->Data = newData;
    this->NumberOfTuples = numberOfTuples;
    this->NumberOfComponents = numberOfComponents;
    ++this->UploadCount;
  }

  void Release()
  {
    this->Data.clear();
    this->NumberOfComponents = 0;
    this->NumberOfTuples = 0;
  }

  int GetNumberOfComponents() const { return this->NumberOfComponents; }
  int GetNumberOfTuples() const { return this->NumberOfTuples; }
  int GetUploadCount() const { return this->UploadCount; }

  double GetValue(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Data.size()))
    {
      return 0.0;
    }
    return this->Data[static_cast<size_t>(index)];
  }

private:
  std::vector<double> Data;
  int NumberOfComponents;
  int NumberOfTuples;
  int UploadCount;
};
