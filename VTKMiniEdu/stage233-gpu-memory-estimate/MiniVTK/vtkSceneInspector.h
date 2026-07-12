#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkSceneInspector
{
public:
  vtkSceneInspector()
  {
  }

  void AddRenderer(const char* name, int layer)
  {
    RendererInfo renderer;
    renderer.Name = name ? name : "";
    renderer.Layer = layer;
    this->Renderers.push_back(renderer);
  }

  void AddActor(const char* rendererName, const char* actorName,
    const char* mapperName, const char* dataName)
  {
    RendererInfo* renderer = this->FindRenderer(rendererName);
    if (!renderer)
    {
      return;
    }

    ActorInfo actor;
    actor.Name = actorName ? actorName : "";
    actor.MapperName = mapperName ? mapperName : "";
    actor.DataName = dataName ? dataName : "";
    renderer->Actors.push_back(actor);
  }

  int GetNumberOfRenderers() const
  {
    return static_cast<int>(this->Renderers.size());
  }

  const char* GetRendererName(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Renderers.size()))
    {
      return "";
    }
    return this->Renderers[static_cast<std::size_t>(index)].Name.c_str();
  }

  int GetNumberOfActors(const char* rendererName) const
  {
    const RendererInfo* renderer = this->FindRenderer(rendererName);
    return renderer ? static_cast<int>(renderer->Actors.size()) : 0;
  }

  const char* GetActorName(const char* rendererName, int actorIndex) const
  {
    const ActorInfo* actor = this->GetActor(rendererName, actorIndex);
    return actor ? actor->Name.c_str() : "";
  }

  std::string BuildReport() const
  {
    std::ostringstream report;
    for (std::size_t r = 0; r < this->Renderers.size(); ++r)
    {
      if (r > 0)
      {
        report << "\n";
      }
      report << "Renderer " << this->Renderers[r].Name
             << " layer=" << this->Renderers[r].Layer;
      for (std::size_t a = 0; a < this->Renderers[r].Actors.size(); ++a)
      {
        const ActorInfo& actor = this->Renderers[r].Actors[a];
        report << "\n  " << actor.Name
               << " mapper=" << actor.MapperName
               << " data=" << actor.DataName;
      }
    }
    return report.str();
  }

private:
  struct ActorInfo
  {
    std::string Name;
    std::string MapperName;
    std::string DataName;
  };

  struct RendererInfo
  {
    std::string Name;
    int Layer;
    std::vector<ActorInfo> Actors;
  };

  RendererInfo* FindRenderer(const char* name)
  {
    const std::string rendererName = name ? name : "";
    for (std::size_t i = 0; i < this->Renderers.size(); ++i)
    {
      if (this->Renderers[i].Name == rendererName)
      {
        return &this->Renderers[i];
      }
    }
    return 0;
  }

  const RendererInfo* FindRenderer(const char* name) const
  {
    const std::string rendererName = name ? name : "";
    for (std::size_t i = 0; i < this->Renderers.size(); ++i)
    {
      if (this->Renderers[i].Name == rendererName)
      {
        return &this->Renderers[i];
      }
    }
    return 0;
  }

  const ActorInfo* GetActor(const char* rendererName, int actorIndex) const
  {
    const RendererInfo* renderer = this->FindRenderer(rendererName);
    if (!renderer || actorIndex < 0 || actorIndex >= static_cast<int>(renderer->Actors.size()))
    {
      return 0;
    }
    return &renderer->Actors[static_cast<std::size_t>(actorIndex)];
  }

  std::vector<RendererInfo> Renderers;
};
