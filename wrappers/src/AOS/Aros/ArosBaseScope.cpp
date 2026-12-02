//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "ArosBaseScope.hpp"

#include <aros/arosbase.h>
#include <proto/exec.h>
#include <stdexcept>

struct Library *ArosBase = nullptr;

ArosBaseScope::ArosBaseScope(const bool optional)
{
    if (ArosBase != nullptr)
    {
        auto error = std::string { __PRETTY_FUNCTION__ } + AROSLIBNAME " already open!";
        throw std::runtime_error(error);
    }

    if (!(ArosBase = OpenLibrary(AROSLIBNAME, AROSLIBVERSION)))
    {
        if (optional)
            return;

        auto error = std::string { __PRETTY_FUNCTION__ } + " failed to open " + AROSLIBNAME;
        throw std::runtime_error(error);
    }
}

ArosBaseScope::~ArosBaseScope()
{
    if (ArosBase != nullptr)
    {
        CloseLibrary(ArosBase);
        ArosBase = nullptr;
    }
}

bool ArosBaseScope::isOpen() const
{
    return ArosBase != nullptr;
}

struct Library *ArosBaseScope::library() const
{
    return ArosBase;
}
