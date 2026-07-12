#pragma once

#include <sstream>
#include <string>

class vtkPerformanceCounter
{
public:
  vtkPerformanceCounter()
  {
    this->Reset();
  }

  void BeginFrame()
  {
    this->FrameOpen = true;
  }

  void EndFrame()
  {
    if (this->FrameOpen)
    {
      ++this->FrameCount;
      this->FrameOpen = false;
    }
  }

  void RecordDrawCall()
  {
    ++this->DrawCallCount;
  }

  void RecordBufferUpload(int numberOfBytes)
  {
    ++this->BufferUploadCount;
    if (numberOfBytes > 0)
    {
      this->UploadedByteCount += numberOfBytes;
    }
  }

  void RecordPipelineUpdate()
  {
    ++this->PipelineUpdateCount;
  }

  int GetFrameCount() const
  {
    return this->FrameCount;
  }

  int GetDrawCallCount() const
  {
    return this->DrawCallCount;
  }

  int GetBufferUploadCount() const
  {
    return this->BufferUploadCount;
  }

  int GetUploadedByteCount() const
  {
    return this->UploadedByteCount;
  }

  int GetPipelineUpdateCount() const
  {
    return this->PipelineUpdateCount;
  }

  double GetAverageDrawCallsPerFrame() const
  {
    if (this->FrameCount == 0)
    {
      return 0.0;
    }
    return static_cast<double>(this->DrawCallCount) / static_cast<double>(this->FrameCount);
  }

  std::string BuildSummary() const
  {
    std::ostringstream text;
    text << "frames=" << this->FrameCount
         << " drawCalls=" << this->DrawCallCount
         << " uploads=" << this->BufferUploadCount
         << " uploadedBytes=" << this->UploadedByteCount
         << " pipelineUpdates=" << this->PipelineUpdateCount;
    return text.str();
  }

  void Reset()
  {
    this->FrameOpen = false;
    this->FrameCount = 0;
    this->DrawCallCount = 0;
    this->BufferUploadCount = 0;
    this->UploadedByteCount = 0;
    this->PipelineUpdateCount = 0;
  }

private:
  bool FrameOpen;
  int FrameCount;
  int DrawCallCount;
  int BufferUploadCount;
  int UploadedByteCount;
  int PipelineUpdateCount;
};
