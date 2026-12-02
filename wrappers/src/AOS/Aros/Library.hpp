//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include "std/optional.hpp"

#include <aros/inquire.h>
#include <exec/types.h>

#include <string>

namespace AOS::Aros
{
    struct ArosInfo
    {
        std::uint32_t version { 0 }; // AROS major version.
        std::uint32_t releaseMajor { 0 }; // Major release number.
        std::uint32_t releaseMinor { 0 }; // Minor release number.
        std::int32_t releaseDate { 0 }; // Days since 1978-01-01.
        std::optional<std::string> buildDate; // Build date string, if provided.
        std::optional<std::string> variant; // Distribution name, if set.
        std::optional<std::string> architecture; // Target architecture name, if provided.
        std::int32_t abiMajor { 0 }; // Major ABI version; -1 means the ABI is under development.
        std::optional<APTR> kickstartBase; // Kickstart ROM base address; only available on native AROS.
        std::optional<std::uint32_t> kickstartSize; // Kickstart ROM size in bytes.
        std::optional<std::uint16_t> kickstartVersion; // Major Kickstart version; only available on native AROS.
        std::optional<std::uint16_t> kickstartRevision; // Minor Kickstart revision; only available on native AROS.
    };

    struct Library
    {
        static ArosInfo GetArosInfo();

        /// @brief calls aros/ArosInquire(tagList)
        static ULONG libArosInquire(const TagsScope &tags) noexcept;
    };
}