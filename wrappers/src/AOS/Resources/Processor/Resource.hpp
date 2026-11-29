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

#include "CPUInfo.hpp"
#include "ResourceScope.hpp"

#include <cstdint>
#include <vector>

namespace AOS::Processor
{
    class ResourceCore
    {
        friend class td::Singleton<ResourceCore>;

        ResourceScope mResourceScope;

        ResourceCore();

      public:
        std::uint32_t GetCPUsCount() const;
        CPUInfo GetCPU(std::uint32_t processorIndex) const;
        std::vector<CPUInfo> GetAllCPUs() const;
    };

    /// @brief Main processor resource singleton.
    typedef class td::Singleton<ResourceCore> Resource;
}