//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include <cstddef>

namespace AOS::Processor
{
    enum class CPUFeature
    {
        FPU,
        ALTIVEC,
        VMX,
        MMX,
        MMXEXT,
        D3DNOW,
        D3DNOWEXT,
        SSE,
        SSE2,
        SSE3,
        SSSE3,
        SSE41,
        SSE42,
        SSE4A,
        VME,
        PSE,
        PAE,
        CX8,
        APIC,
        CMOV,
        PSE36,
        CLFSH,
        ACPI,
        FXSR,
        HTT,
        CX16,
        Virtualization,
        NoExecutionBit,
        Mode64Bit,
        MSR,
        VFP,
        VFPv3,
        VFPv3D16,
        NEON,
        VFPv4,
        THUMB,
        THUMBEE,
        BranchPred,
        SecurityExt,
        AMMX,
        AVX,
        AES,
        Virtualized,
        Count,
    };

    constexpr std::size_t CPUFeatureCount = static_cast<std::size_t>(CPUFeature::Count);
}
