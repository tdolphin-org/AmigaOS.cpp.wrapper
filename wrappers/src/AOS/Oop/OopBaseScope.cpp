//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "OopBaseScope.hpp"

#include <proto/exec.h>
#include <oop/oop.h>
#include <stdexcept>

struct Library *OOPBase = nullptr;

OopBaseScope::OopBaseScope(const bool optional)
{
    if (OOPBase != nullptr)
    {
        auto error = std::string { __PRETTY_FUNCTION__ } + AROSOOP_NAME " already open!";
        throw std::runtime_error(error);
    }

    if (!(OOPBase = OpenLibrary(AROSOOP_NAME, 0)))
    {
        if (optional)
            return;

        auto error = std::string { __PRETTY_FUNCTION__ } + " failed to open " AROSOOP_NAME;
        throw std::runtime_error(error);
    }
}

OopBaseScope::~OopBaseScope()
{
    if (OOPBase != nullptr)
    {
        CloseLibrary(OOPBase);
        OOPBase = nullptr;
    }
}

bool OopBaseScope::isOpen() const
{
    return OOPBase != nullptr;
}

struct Library *OopBaseScope::library() const
{
    return OOPBase;
}
