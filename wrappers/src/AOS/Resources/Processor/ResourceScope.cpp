//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "ResourceScope.hpp"

#include <proto/exec.h>
#include <proto/processor.h>
#include <resources/processor.h>
#include <stdexcept>

APTR ProcessorBase = nullptr;

namespace AOS::Processor
{
    ResourceScope::ResourceScope(bool exceptionOnError)
    {
        ProcessorBase = OpenResource(PROCESSORNAME);
        if (ProcessorBase == nullptr && exceptionOnError)
        {
            auto error = std::string { __PRETTY_FUNCTION__ } + " OpenResource(\"" PROCESSORNAME "\", ...) failed!";
            throw std::runtime_error(error);
        }
    }

    ResourceScope::~ResourceScope()
    {
        // There is no CloseResource() function (see comment in exec.library/OpenResource() function), so we don't close the resource here.
    }

    APTR ResourceScope::resource() const
    {
        return ProcessorBase;
    }

    bool ResourceScope::isOpen() const
    {
        return ProcessorBase != nullptr;
    }
}
