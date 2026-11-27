//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#if !defined(__AROS__)
#error "ProcessorResource is only for AROS"
#endif

#include <exec/types.h>

namespace AOS
{
    /// @brief Scope guard for the processor.resource
    class ProcessorResourceScope
    {
      public:
        ProcessorResourceScope(bool exceptionOnError = true);
        ~ProcessorResourceScope();

        APTR resource() const;
        bool isOpen() const;
    };
}
