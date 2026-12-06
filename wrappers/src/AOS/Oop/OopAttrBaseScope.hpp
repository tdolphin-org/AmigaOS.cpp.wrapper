//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include <oop/oop.h>

#include <string>

class OopAttrBaseScope
{
  public:
    /// @brief obtains the attribute base for an OOP interface
    /// @param optional true if failure to obtain the attribute base is allowed
    OopAttrBaseScope(const std::string &interfaceID, const bool optional = false);
    ~OopAttrBaseScope();

    OopAttrBaseScope(const OopAttrBaseScope &) = delete;
    OopAttrBaseScope &operator=(const OopAttrBaseScope &) = delete;
    OopAttrBaseScope(OopAttrBaseScope &&) = delete;
    OopAttrBaseScope &operator=(OopAttrBaseScope &&) = delete;

    bool isOpen() const;
    OOP_AttrBase attrBase() const;

  private:
    std::string _interfaceID;
    OOP_AttrBase _attrBase = 0;
};
