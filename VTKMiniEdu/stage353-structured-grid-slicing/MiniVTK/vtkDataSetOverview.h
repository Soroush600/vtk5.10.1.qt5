#ifndef MINI_VTK_DATA_SET_OVERVIEW_H
#define MINI_VTK_DATA_SET_OVERVIEW_H

#include <sstream>
#include <string>
#include <vector>

class vtkDataSetOverview
{
public:
  vtkDataSetOverview()
  {
    this->AddObject("vtkDataObject", "所有数据对象的共同基类，持有 field data");
    this->AddObject("vtkDataSet", "几何数据集基类，抽象点、单元和 bounds");
    this->AddObject("vtkPolyData", "显式表达点、线、多边形和面片的表面数据");
    this->AddObject("vtkImageData", "规则图像网格，使用 extent、spacing、origin 表达几何");
    this->AddObject("vtkStructuredGrid", "规则 i/j/k 拓扑，显式保存每个点坐标");
    this->AddObject("vtkRectilinearGrid", "规则拓扑，使用 X/Y/Z 三个坐标数组表达非均匀轴");
    this->AddObject("vtkUnstructuredGrid", "显式 cell 类型和 point id 列表表达任意网格");
    this->AddObject("vtkDataSetAttributes", "统一 point data 和 cell data 的数组集合");
    this->AddObject("vtkFieldData", "保存不绑定具体 point/cell 的属性数组");
    this->AddObject("vtkDataArray", "属性数组抽象基类，隐藏具体数值类型");
    this->AddObject("vtkCellLocator", "基于 cell bounds 的轻量空间查询");
    this->AddObject("vtkPointLocator", "基于点缓存的轻量最近点查询");
    this->AddObject("vtkDataSetCopySummary", "总结结构拷贝、浅拷贝和深拷贝语义");

    this->AddRelation("vtkDataObject", "vtkFieldData", "数据对象保存非几何 field data");
    this->AddRelation("vtkDataSet", "vtkDataObject", "数据集继承数据对象，并增加几何查询接口");
    this->AddRelation("vtkPolyData", "vtkDataSet", "PolyData 是显式表面数据集");
    this->AddRelation("vtkImageData", "vtkDataSet", "ImageData 是规则图像数据集");
    this->AddRelation("vtkStructuredGrid", "vtkDataSet", "StructuredGrid 是结构网格数据集");
    this->AddRelation("vtkRectilinearGrid", "vtkDataSet", "RectilinearGrid 是直角但非均匀坐标数据集");
    this->AddRelation("vtkUnstructuredGrid", "vtkDataSet", "UnstructuredGrid 是非结构数据集");
    this->AddRelation("vtkDataSetAttributes", "vtkDataArray", "属性集合保存 scalars、normals、tcoords 等数组");
    this->AddRelation("vtkPolyData", "vtkDataSetAttributes", "PolyData 持有 point data 和 cell data");
    this->AddRelation("vtkUnstructuredGrid", "vtkCellLocator", "CellLocator 从非结构网格构建 cell bounds 查询缓存");
    this->AddRelation("vtkUnstructuredGrid", "vtkPointLocator", "PointLocator 从非结构网格构建点查询缓存");
    this->AddRelation("vtkDataSetCopySummary", "vtkPolyData", "复制语义总结与 PolyData 的 CopyStructure/ShallowCopy/DeepCopy 对应");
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
    stream << "数据集体系总览\n";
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

#endif
