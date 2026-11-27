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
    enum class Vendor : unsigned long
    {
        UNKNOWN = VENDOR_UNKNOWN,
        AMD = VENDOR_AMD,
        INTEL = VENDOR_INTEL,
        CYRIX = VENDOR_CYRIX,
        UMC = VENDOR_UMC,
        NEXGEN = VENDOR_NEXGEN,
        CENTAUR = VENDOR_CENTAUR,
        RISE = VENDOR_RISE,
        SIS = VENDOR_SIS,
        TRANSMETA = VENDOR_TRANSMETA,
        NSC = VENDOR_NSC,
        MOTOROLA = VENDOR_MOTOROLA,
    };
}
