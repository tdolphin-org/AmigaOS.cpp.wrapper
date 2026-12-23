//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "OopObjectScope.hpp"

#include <proto/oop.h>
#include <stdexcept>
#include <string>

extern struct Library *OOPBase;

OopObjectScope::OopObjectScope(const AOS::Oop::OopClass cls, const bool optional)
{
    if (OOPBase == nullptr)
    {
        if (optional)
            return;
        auto error = std::string { __PRETTY_FUNCTION__ } + " requires OopBaseScope to be open";
        throw std::logic_error(error);
    }

    _object = (OOP_Object *)OOP_NewObject(nullptr, AOS::Oop::ClassName(cls), nullptr);
    if (_object == nullptr && !optional)
    {
        auto error = std::string { __PRETTY_FUNCTION__ } + " failed to create object of class " + AOS::Oop::ClassName(cls);
        throw std::runtime_error(error);
    }
}

OopObjectScope::~OopObjectScope()
{
    if (_object != nullptr)
    {
        OOP_DisposeObject(_object);
        _object = nullptr;
    }
}

bool OopObjectScope::isOpen() const
{
    return _object != nullptr;
}

OOP_Object *OopObjectScope::object() const
{
    return _object;
}
