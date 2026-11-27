//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#if !defined(__AROS__)
#error "Processor resource is only available on AROS"
#endif

#include "Core/Singleton.hpp"

#include "ResourceScope.hpp"

namespace AOS::Processor
{
    class ResourceCore
    {
        friend class td::Singleton<ResourceCore>;

        ResourceScope mResourceScope;

        ResourceCore();
    };

    /// @brief Main processor resource singleton.
    typedef class td::Singleton<ResourceCore> Resource;
}