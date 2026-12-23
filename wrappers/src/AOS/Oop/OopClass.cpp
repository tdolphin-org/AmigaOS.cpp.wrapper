//
//  AmigaOS C++ wrapper
//
//  (c) 2026 TDolphin
//

#include "OopClass.hpp"

#include <hidd/pci.h>

namespace AOS::Oop
{
    const char *ClassName(OopClass cls)
    {
        switch (cls)
        {
            case OopClass::Hidd_PCI:
                return CLID_Hidd_PCI;
        }

        return nullptr;
    }
}
