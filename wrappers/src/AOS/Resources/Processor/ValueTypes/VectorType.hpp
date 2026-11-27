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
    enum class VectorType : unsigned long
    {
        NONE = VECTORTYPE_NONE,
        ALTIVEC = VECTORTYPE_ALTIVEC,
        VMX = VECTORTYPE_VMX,
        MMX = VECTORTYPE_MMX,
        MMXEXT = VECTORTYPE_MMXEXT,
        D3DNOW = VECTORTYPE_3DNOW,
        D3DNOWEXT = VECTORTYPE_3DNOWEXT,
        SSE = VECTORTYPE_SSE,
        SSE2 = VECTORTYPE_SSE2,
        SSE3 = VECTORTYPE_SSE3,
        SSSE3 = VECTORTYPE_SSSE3,
        SSE41 = VECTORTYPE_SSE41,
        SSE42 = VECTORTYPE_SSE42,
        SSE4A = VECTORTYPE_SSE4A,
        AVX = VECTORTYPE_AVX,
        VFP = VECTORTYPE_VFP,
        VFPv3 = VECTORTYPE_VFPv3,
        NEON = VECTORTYPE_NEON,
        AMMX = VECTORTYPE_AMMX,
    };
}
