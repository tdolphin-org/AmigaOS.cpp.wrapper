//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include "OopClass.hpp"

#include <oop/oop.h>

class OopObjectScope
{
  public:
    /// @brief creates OOP object of given class, disposed on destruction
    /// @param cls OOP class to create
    /// @param optional true if failure to create the object is allowed
    OopObjectScope(const AOS::Oop::OopClass cls, const bool optional = false);
    ~OopObjectScope();

    OopObjectScope(const OopObjectScope &) = delete;
    OopObjectScope &operator=(const OopObjectScope &) = delete;
    OopObjectScope(OopObjectScope &&) = delete;
    OopObjectScope &operator=(OopObjectScope &&) = delete;

    bool isOpen() const;
    OOP_Object *object() const;

  private:
    OOP_Object *_object = nullptr;
};
