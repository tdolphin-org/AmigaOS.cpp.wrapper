//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include "ValueTypes/CPUFamily.hpp"
#include "ValueTypes/CPUFeature.hpp"
#include "ValueTypes/Endianness.hpp"
#include "ValueTypes/ProcessorArchitecture.hpp"
#include "ValueTypes/VectorType.hpp"

#include <bitset>
#include <cstdint>
#include <string>

namespace AOS::Processor
{
    struct CPUInfo
    {
        CPUFamily family = CPUFamily::UNKNOWN; // Processor family.
        std::uint32_t model = 0; // Processor model; ARM uses a manufacturer-specific part number.
        std::string modelString; // Human-readable processor model name.
        std::uint32_t version = 0; // Processor version; ARM encodes revision and variant.
        std::uint64_t frontsideSpeed = 0; // Current front-side bus speed in Hz.
        std::uint64_t processorSpeed = 0; // Current CPU speed in Hz.
        std::uint32_t l1CacheSize = 0; // L1 cache size in kB.
        std::uint32_t l2CacheSize = 0; // L2 cache size in kB.
        std::uint32_t l3CacheSize = 0; // L3 cache size in kB.
        VectorType vectorUnit = VectorType::NONE; // Available vector unit.
        std::uint32_t cacheLineSize = 0; // Cache-line size in bytes; smallest size if levels differ.
        std::uint32_t l1DataCacheSize = 0; // L1 data cache size in kB.
        std::uint32_t l1InstructionCacheSize = 0; // L1 instruction cache size in kB.
        ProcessorArchitecture architecture = ProcessorArchitecture::UNKNOWN; // Processor architecture.
        Endianness endianness = Endianness::UNKNOWN; // Processor byte order.
        std::uint32_t processorLoad = 0; // CPU load in [0, 0xffffffff], not a percentage.
        std::uint32_t vendorId = 0; // Vendor ID; ARM uses ARM implementer IDs.
        std::bitset<CPUFeatureCount> features; // Supported CPU features.

        bool Supports(const CPUFeature feature) const noexcept
        {
            const auto index = static_cast<std::size_t>(feature);
            return index < features.size() && features.test(index);
        }
    };

    // converts a enums to a human-readable string.

    std::string to_string(CPUFamily family);
    std::string to_string(CPUFeature feature);
    std::string to_string(Endianness endianness);
    std::string to_string(VectorType vectorType);
    std::string to_string(ProcessorArchitecture architecture);
}
