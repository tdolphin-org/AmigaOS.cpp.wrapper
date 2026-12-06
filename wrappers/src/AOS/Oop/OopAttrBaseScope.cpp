//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "OopAttrBaseScope.hpp"

#include <proto/oop.h>
#include <stdexcept>

extern struct Library *OOPBase;

OopAttrBaseScope::OopAttrBaseScope(const std::string &interfaceID, const bool optional)
  : _interfaceID(interfaceID)
{
    if (OOPBase == nullptr)
    {
        if (optional)
            return;
        auto error = std::string { __PRETTY_FUNCTION__ } + " requires OopBaseScope to be open";
        throw std::logic_error(error);
    }

    _attrBase = OOP_ObtainAttrBase(_interfaceID.c_str());
    if (_attrBase == 0 && !optional)
    {
        auto error = std::string { __PRETTY_FUNCTION__ } + " failed to obtain attribute base for " + _interfaceID;
        throw std::runtime_error(error);
    }
}

OopAttrBaseScope::~OopAttrBaseScope()
{
    if (_attrBase != 0)
    {
        OOP_ReleaseAttrBase(_interfaceID.c_str());
        _attrBase = 0;
    }
}

bool OopAttrBaseScope::isOpen() const
{
    return _attrBase != 0;
}

OOP_AttrBase OopAttrBaseScope::attrBase() const
{
    return _attrBase;
}