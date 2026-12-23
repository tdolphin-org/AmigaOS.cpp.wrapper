//
//  AmigaOS C++ wrapper
//
//  (c) 2026 TDolphin
//

#pragma once

namespace AOS::Oop
{
    enum class OopClass
    {
        Hidd_PCI,
    };

    /// @brief returns the class ID string (CLID_*) for the given OOP class
    const char *ClassName(OopClass cls);
}
