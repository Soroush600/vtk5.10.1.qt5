#ifndef MINI_VTK_RENDER_TIMER_H
#define MINI_VTK_RENDER_TIMER_H

#include <chrono>

class vtkRenderTimer
{
public:
  vtkRenderTimer()
    : LastFrameMilliseconds(0.0),
      LastPipelineUpdateMilliseconds(0.0),
      LastMapperUploadMilliseconds(0.0),
      FrameCount(0),
      PipelineUpdateCount(0),
      MapperUploadCount(0)
  {
  }

  void StartFrame()
  {
    this->FrameStart = Clock::now();
  }

  void EndFrame()
  {
    this->LastFrameMilliseconds = this->ElapsedMilliseconds(this->FrameStart);
    ++this->FrameCount;
  }

  void StartPipelineUpdate()
  {
    this->PipelineUpdateStart = Clock::now();
  }

  void EndPipelineUpdate()
  {
    this->LastPipelineUpdateMilliseconds = this->ElapsedMilliseconds(this->PipelineUpdateStart);
    ++this->PipelineUpdateCount;
  }

  void StartMapperUpload()
  {
    this->MapperUploadStart = Clock::now();
  }

  void EndMapperUpload()
  {
    this->LastMapperUploadMilliseconds = this->ElapsedMilliseconds(this->MapperUploadStart);
    ++this->MapperUploadCount;
  }

  double GetLastFrameMilliseconds() const { return this->LastFrameMilliseconds; }
  double GetLastPipelineUpdateMilliseconds() const { return this->LastPipelineUpdateMilliseconds; }
  double GetLastMapperUploadMilliseconds() const { return this->LastMapperUploadMilliseconds; }
  int GetFrameCount() const { return this->FrameCount; }
  int GetPipelineUpdateCount() const { return this->PipelineUpdateCount; }
  int GetMapperUploadCount() const { return this->MapperUploadCount; }

private:
  typedef std::chrono::steady_clock Clock;

  double ElapsedMilliseconds(const Clock::time_point& start) const
  {
    const Clock::time_point stop = Clock::now();
    return std::chrono::duration<double, std::milli>(stop - start).count();
  }

  Clock::time_point FrameStart;
  Clock::time_point PipelineUpdateStart;
  Clock::time_point MapperUploadStart;
  double LastFrameMilliseconds;
  double LastPipelineUpdateMilliseconds;
  double LastMapperUploadMilliseconds;
  int FrameCount;
  int PipelineUpdateCount;
  int MapperUploadCount;
};

#endif
