//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include <dos/datetime.h>

#include <cstdint>

namespace AOS::Dos
{
    enum class DateFormat : std::uint8_t
    {
        Dos = FORMAT_DOS,
        International = FORMAT_INT,
        Usa = FORMAT_USA,
        Canadian = FORMAT_CDN,
        CurrentLocale = FORMAT_DEF,
    };
}
