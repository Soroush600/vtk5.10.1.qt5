#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkOpenGLBackendSummary
{
public:
  vtkOpenGLBackendSummary()
  {
    this->AddObject("vtkOpenGLPolyDataMapper", "把 PolyData 展开为 GPU buffer，并驱动 shader / VAO 绘制");
    this->AddObject("vtkOpenGLBufferObject", "保存顶点、法线、颜色、纹理坐标等数组上传结果");
    this->AddObject("vtkOpenGLVertexArrayObject", "记录 shader attribute 与 buffer 的绑定关系");
    this->AddObject("vtkShaderProgram", "保存 shader 源码、replacement、attribute 和 uniform 状态");
    this->AddObject("vtkShaderCache", "按 shader 源码 key 复用已编译 program");
    this->AddObject("vtkUniformManager", "集中收集并应用 uniform");
    this->AddObject("vtkTextureObject", "封装 color / depth texture 的创建和释放");
    this->AddObject("vtkOpenGLFramebufferObject", "封装 FBO 与 color/depth attachment");
    this->AddObject("vtkOffscreenRenderTarget", "组合 texture 和 FBO 表达离屏渲染目标");
    this->AddObject("vtkGPUResourceManager", "统一追踪并释放后端资源");
    this->AddObject("vtkOpenGLState", "缓存颜色、线宽、点大小、polygon mode 和 blend 状态");
    this->AddObject("vtkRenderPass", "把一次渲染策略从 renderer 中拆出");

    this->AddRelation("vtkOpenGLPolyDataMapper", "vtkOpenGLBufferObject", "mapper 构建 VBO 保存几何数组");
    this->AddRelation("vtkOpenGLPolyDataMapper", "vtkOpenGLVertexArrayObject", "mapper 绑定 VAO 描述 attribute 输入");
    this->AddRelation("vtkOpenGLPolyDataMapper", "vtkShaderProgram", "mapper 构建并使用 shader program");
    this->AddRelation("vtkUniformManager", "vtkShaderProgram", "uniform manager 把矩阵、颜色、灯光写入 shader");
    this->AddRelation("vtkShaderCache", "vtkShaderProgram", "shader cache 复用相同源码对应的 program");
    this->AddRelation("vtkTextureObject", "vtkOpenGLFramebufferObject", "FBO 通过 texture 保存 color/depth attachment");
    this->AddRelation("vtkOffscreenRenderTarget", "vtkOpenGLFramebufferObject", "离屏目标持有 FBO 并控制 begin/end");
    this->AddRelation("vtkOffscreenRenderTarget", "vtkTextureObject", "离屏目标持有 color/depth texture");
    this->AddRelation("vtkGPUResourceManager", "vtkOpenGLBufferObject", "资源管理器统一释放 buffer");
    this->AddRelation("vtkGPUResourceManager", "vtkOpenGLFramebufferObject", "资源管理器统一释放 FBO");
    this->AddRelation("vtkRenderPass", "vtkOpenGLState", "render pass 决定何时切换 OpenGL 状态");
  }

  int GetNumberOfObjects() const
  {
    return static_cast<int>(this->Objects.size());
  }

  int GetNumberOfRelations() const
  {
    return static_cast<int>(this->Relations.size());
  }

  bool HasObject(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    const std::string target(name);
    for (size_t i = 0; i < this->Objects.size(); ++i)
    {
      if (this->Objects[i].Name == target)
      {
        return true;
      }
    }
    return false;
  }

  bool HasRelation(const char* from, const char* to) const
  {
    if (!from || !to)
    {
      return false;
    }
    const std::string source(from);
    const std::string target(to);
    for (size_t i = 0; i < this->Relations.size(); ++i)
    {
      if (this->Relations[i].From == source && this->Relations[i].To == target)
      {
        return true;
      }
    }
    return false;
  }

  std::string BuildText() const
  {
    std::ostringstream stream;
    stream << "OpenGL 后端对象总结\n";
    stream << "\n对象:\n";
    for (size_t i = 0; i < this->Objects.size(); ++i)
    {
      stream << "- " << this->Objects[i].Name << ": " << this->Objects[i].Role << "\n";
    }
    stream << "\n关系:\n";
    for (size_t i = 0; i < this->Relations.size(); ++i)
    {
      stream << "- " << this->Relations[i].From << " -> " << this->Relations[i].To
        << ": " << this->Relations[i].Reason << "\n";
    }
    return stream.str();
  }

private:
  struct ObjectInfo
  {
    std::string Name;
    std::string Role;
  };

  struct RelationInfo
  {
    std::string From;
    std::string To;
    std::string Reason;
  };

  void AddObject(const char* name, const char* role)
  {
    ObjectInfo info;
    info.Name = name ? name : "";
    info.Role = role ? role : "";
    this->Objects.push_back(info);
  }

  void AddRelation(const char* from, const char* to, const char* reason)
  {
    RelationInfo info;
    info.From = from ? from : "";
    info.To = to ? to : "";
    info.Reason = reason ? reason : "";
    this->Relations.push_back(info);
  }

  std::vector<ObjectInfo> Objects;
  std::vector<RelationInfo> Relations;
};
