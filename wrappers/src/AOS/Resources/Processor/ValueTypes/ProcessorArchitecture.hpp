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
    enum class ProcessorArchitecture : unsigned long
    {
        UNKNOWN = PROCESSORARCH_UNKNOWN,
        M68K = PROCESSORARCH_M68K,
        PPC = PROCESSORARCH_PPC,
        X86 = PROCESSORARCH_X86,
        ARM = PROCESSORARCH_ARM,
    };
}
