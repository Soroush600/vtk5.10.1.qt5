#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkClassHierarchyDumper
{
public:
  vtkClassHierarchyDumper()
  {
  }

  void AddClass(const char* className, const char* superclassName)
  {
    ClassNode node;
    node.Name = className ? className : "";
    node.Superclass = superclassName ? superclassName : "";
    this->Classes.push_back(node);
  }

  int GetNumberOfClasses() const
  {
    return static_cast<int>(this->Classes.size());
  }

  const char* GetClassName(int index) const
  {
    const ClassNode* node = this->GetClass(index);
    return node ? node->Name.c_str() : "";
  }

  const char* GetSuperclassName(const char* className) const
  {
    const ClassNode* node = this->FindClass(className);
    return node ? node->Superclass.c_str() : "";
  }

  int GetDepth(const char* className) const
  {
    const ClassNode* node = this->FindClass(className);
    if (!node)
    {
      return -1;
    }

    int depth = 0;
    while (!node->Superclass.empty())
    {
      node = this->FindClass(node->Superclass.c_str());
      if (!node)
      {
        break;
      }
      ++depth;
    }
    return depth;
  }

  std::string BuildTree() const
  {
    std::ostringstream tree;
    bool firstRoot = true;
    for (std::size_t i = 0; i < this->Classes.size(); ++i)
    {
      if (this->Classes[i].Superclass.empty())
      {
        if (!firstRoot)
        {
          tree << "\n";
        }
        this->AppendTreeNode(tree, this->Classes[i].Name, 0);
        firstRoot = false;
      }
    }
    return tree.str();
  }

  std::string BuildSummary() const
  {
    std::ostringstream summary;
    for (std::size_t i = 0; i < this->Classes.size(); ++i)
    {
      if (i > 0)
      {
        summary << "\n";
      }
      summary << this->Classes[i].Name << " -> " << this->Classes[i].Superclass;
    }
    return summary.str();
  }

private:
  struct ClassNode
  {
    std::string Name;
    std::string Superclass;
  };

  const ClassNode* GetClass(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Classes.size()))
    {
      return 0;
    }
    return &this->Classes[static_cast<std::size_t>(index)];
  }

  const ClassNode* FindClass(const char* className) const
  {
    const std::string name = className ? className : "";
    for (std::size_t i = 0; i < this->Classes.size(); ++i)
    {
      if (this->Classes[i].Name == name)
      {
        return &this->Classes[i];
      }
    }
    return 0;
  }

  void AppendTreeNode(std::ostringstream& tree, const std::string& className, int depth) const
  {
    for (int i = 0; i < depth; ++i)
    {
      tree << "  ";
    }
    tree << className;

    for (std::size_t i = 0; i < this->Classes.size(); ++i)
    {
      if (this->Classes[i].Superclass == className)
      {
        tree << "\n";
        this->AppendTreeNode(tree, this->Classes[i].Name, depth + 1);
      }
    }
  }

  std::vector<ClassNode> Classes;
};
