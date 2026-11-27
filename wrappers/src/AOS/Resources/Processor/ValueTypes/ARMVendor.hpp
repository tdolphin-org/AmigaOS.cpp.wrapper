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
    enum class ARMVendor : unsigned long
    {
        ARMLTD = ARM_VENDOR_ARMLTD,
        DEC = ARM_VENDOR_DEC,
        MOTOROLA = ARM_VENDOR_MOTOROLA,
        QUALCOMM = ARM_VENDOR_QUALCOMM,
        MARVELL = ARM_VENDOR_MARVELL,
        INTEL = ARM_VENDOR_INTEL,
    };
}
