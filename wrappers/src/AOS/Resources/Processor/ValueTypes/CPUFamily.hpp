//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#if !defined(__AROS__)
#error "Processor value types are only available on AROS"
#endif

#include <resources/processor.h>

namespace AOS::Resources::Processor
{
    enum class CPUFamily : unsigned long
    {
        UNKNOWN = CPUFAMILY_UNKNOWN,
        CPU_60X = CPUFAMILY_60X,
        CPU_7X0 = CPUFAMILY_7X0,
        CPU_74XX = CPUFAMILY_74XX,
        CPU_4XX = CPUFAMILY_4XX,
        AMD_K5 = CPUFAMILY_AMD_K5,
        AMD_K6 = CPUFAMILY_AMD_K6,
        AMD_K7 = CPUFAMILY_AMD_K7,
        AMD_K8 = CPUFAMILY_AMD_K8,
        AMD_K9 = CPUFAMILY_AMD_K9,
        AMD_K10 = CPUFAMILY_AMD_K10,
        INTEL_486 = CPUFAMILY_INTEL_486,
        INTEL_PENTIUM = CPUFAMILY_INTEL_PENTIUM,
        INTEL_PENTIUM_PRO = CPUFAMILY_INTEL_PENTIUM_PRO,
        INTEL_PENTIUM4 = CPUFAMILY_INTEL_PENTIUM4,
        MOTOROLA_68000 = CPUFAMILY_MOTOROLA_68000,
        ARM_3 = CPUFAMILY_ARM_3,
        ARM_4 = CPUFAMILY_ARM_4,
        ARM_4T = CPUFAMILY_ARM_4T,
        ARM_5 = CPUFAMILY_ARM_5,
        ARM_5T = CPUFAMILY_ARM_5T,
        ARM_5TE = CPUFAMILY_ARM_5TE,
        ARM_5TEJ = CPUFAMILY_ARM_5TEJ,
        ARM_6 = CPUFAMILY_ARM_6,
        ARM_7 = CPUFAMILY_ARM_7,
    };
}
