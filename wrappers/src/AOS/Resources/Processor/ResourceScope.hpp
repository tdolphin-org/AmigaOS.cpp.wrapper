//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#if !defined(__AROS__)
#error "Processor resource is only available on AROS"
#endif

#include <exec/types.h>

namespace AOS::Processor
{
    /// @brief Scope guard for the processor.resource
    class ResourceScope
    {
      public:
        ResourceScope(bool exceptionOnError = true);
        ~ResourceScope();

        APTR resource() const;
        bool isOpen() const;
    };
}
