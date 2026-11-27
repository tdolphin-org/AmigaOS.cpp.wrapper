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
    enum class Endianness : unsigned long
    {
        UNKNOWN = ENDIANNESS_UNKNOWN,
        LE = ENDIANNESS_LE,
        BE = ENDIANNESS_BE,
    };
}
