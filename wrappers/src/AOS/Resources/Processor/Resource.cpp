//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "Resource.hpp"

#include "AOS/TagsScope.hpp"

#include <array>
#include <proto/exec.h>
#include <proto/processor.h>
#include <resources/processor.h>
#include <stdexcept>
#include <vector>

namespace AOS::Processor
{
    ResourceCore::ResourceCore() { }

    std::uint32_t ResourceCore::GetCPUsCount() const
    {
        ULONG processorCount = 0;
        TagsScope tags({
            { GCIT_NumberOfProcessors, static_cast<const void *>(&processorCount) },
        });

        GetCPUInfo(tags.tagItems());
        return processorCount;
    }

    CPUInfo ResourceCore::GetCPU(std::uint32_t processorIndex) const
    {
        if (processorIndex >= GetCPUsCount())
            throw std::out_of_range("Processor index is out of range");

        ULONG family = CPUFAMILY_UNKNOWN;
        ULONG model = 0;
        CONST_STRPTR modelString = nullptr;
        ULONG version = 0;
        UQUAD frontsideSpeed = 0;
        UQUAD processorSpeed = 0;
        ULONG l1CacheSize = 0;
        ULONG l2CacheSize = 0;
        ULONG l3CacheSize = 0;
        ULONG vectorUnit = VECTORTYPE_NONE;
        ULONG cacheLineSize = 0;
        ULONG l1DataCacheSize = 0;
        ULONG l1InstructionCacheSize = 0;
        ULONG architecture = PROCESSORARCH_UNKNOWN;
        ULONG endianness = ENDIANNESS_UNKNOWN;
        ULONG processorLoad = 0;
        ULONG vendorId = VENDOR_UNKNOWN;
        std::vector<BOOL> featureValues(CPUFeatureCount, FALSE);

        std::vector<TagItemObject> query = {
            { GCIT_SelectedProcessor, static_cast<unsigned long>(processorIndex) },
            { GCIT_Family, static_cast<const void *>(&family) },
            { GCIT_Model, static_cast<const void *>(&model) },
            { GCIT_ModelString, static_cast<const void *>(&modelString) },
            { GCIT_Version, static_cast<const void *>(&version) },
            { GCIT_FrontsideSpeed, static_cast<const void *>(&frontsideSpeed) },
            { GCIT_ProcessorSpeed, static_cast<const void *>(&processorSpeed) },
            { GCIT_L1CacheSize, static_cast<const void *>(&l1CacheSize) },
            { GCIT_L2CacheSize, static_cast<const void *>(&l2CacheSize) },
            { GCIT_L3CacheSize, static_cast<const void *>(&l3CacheSize) },
            { GCIT_VectorUnit, static_cast<const void *>(&vectorUnit) },
            { GCIT_CacheLineSize, static_cast<const void *>(&cacheLineSize) },
            { GCIT_L1DataCacheSize, static_cast<const void *>(&l1DataCacheSize) },
            { GCIT_L1InstructionCacheSize, static_cast<const void *>(&l1InstructionCacheSize) },
            { GCIT_Architecture, static_cast<const void *>(&architecture) },
            { GCIT_Endianness, static_cast<const void *>(&endianness) },
            { GCIT_ProcessorLoad, static_cast<const void *>(&processorLoad) },
            { GCIT_Vendor, static_cast<const void *>(&vendorId) },
        };

        constexpr std::array<unsigned long, CPUFeatureCount> featureTags = {
            GCIT_SupportsFPU,
            GCIT_SupportsAltiVec,
            GCIT_SupportsVMX,
            GCIT_SupportsMMX,
            GCIT_SupportsMMXEXT,
            GCIT_Supports3DNOW,
            GCIT_Supports3DNOWEXT,
            GCIT_SupportsSSE,
            GCIT_SupportsSSE2,
            GCIT_SupportsSSE3,
            GCIT_SupportsSSSE3,
            GCIT_SupportsSSE41,
            GCIT_SupportsSSE42,
            GCIT_SupportsSSE4A,
            GCIT_SupportsVME,
            GCIT_SupportsPSE,
            GCIT_SupportsPAE,
            GCIT_SupportsCX8,
            GCIT_SupportsAPIC,
            GCIT_SupportsCMOV,
            GCIT_SupportsPSE36,
            GCIT_SupportsCLFSH,
            GCIT_SupportsACPI,
            GCIT_SupportsFXSR,
            GCIT_SupportsHTT,
            GCIT_SupportsCX16,
            GCIT_SupportsVirtualization,
            GCIT_SupportsNoExecutionBit,
            GCIT_Supports64BitMode,
            GCIT_SupportsMSR,
            GCIT_SupportsVFP,
            GCIT_SupportsVFPv3,
            GCIT_SupportsVFPv3D16,
            GCIT_SupportsNeon,
            GCIT_SupportsVFPv4,
            GCIT_SupportsThumb,
            GCIT_SupportsThumbEE,
            GCIT_SupportsBranchPred,
            GCIT_SupportsSecurityExt,
            GCIT_SupportsAMMX,
            GCIT_SupportsAVX,
            GCIT_SupportsAES,
            GCIT_Virtualized,
        };
        static_assert(featureTags.size() == CPUFeatureCount);

        for (std::size_t i = 0; i < featureTags.size(); ++i)
        {
            query.emplace_back(featureTags[i], static_cast<const void *>(&featureValues[i]));
        }

        TagsScope tags(query);
        ::GetCPUInfo(tags.tagItems());

        std::bitset<CPUFeatureCount> features;
        for (std::size_t i = 0; i < featureValues.size(); ++i)
        {
            if (featureValues[i] != FALSE)
                features.set(i);
        }

        return {
            static_cast<CPUFamily>(family),
            model,
            modelString != nullptr ? modelString : "",
            version,
            frontsideSpeed,
            processorSpeed,
            l1CacheSize,
            l2CacheSize,
            l3CacheSize,
            static_cast<VectorType>(vectorUnit),
            cacheLineSize,
            l1DataCacheSize,
            l1InstructionCacheSize,
            static_cast<ProcessorArchitecture>(architecture),
            static_cast<Endianness>(endianness),
            processorLoad,
            vendorId,
            features,
        };
    }

    std::vector<CPUInfo> ResourceCore::GetAllCPUs() const
    {
        std::vector<CPUInfo> cpus;
        const std::uint32_t count = GetCPUsCount();
        cpus.reserve(count);

        for (std::uint32_t i = 0; i < count; ++i)
            cpus.push_back(GetCPU(i));

        return cpus;
    }
}
