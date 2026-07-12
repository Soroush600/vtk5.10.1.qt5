#ifndef MINI_VTK_INFORMATION_KEY_H
#define MINI_VTK_INFORMATION_KEY_H

#include <string>

class vtkInformationKey
{
public:
  vtkInformationKey(const char* name, const char* location)
    : Name(name ? name : "")
    , Location(location ? location : "")
    , FullName()
  {
    this->FullName = this->Location + "::" + this->Name;
  }

  std::string GetName() const
  {
    return this->Name;
  }

  std::string GetLocation() const
  {
    return this->Location;
  }

  std::string GetFullName() const
  {
    return this->FullName;
  }

  bool Matches(const char* name, const char* location) const
  {
    return this->Name == (name ? name : "") &&
      this->Location == (location ? location : "");
  }

private:
  std::string Name;
  std::string Location;
  std::string FullName;
};

#endif
