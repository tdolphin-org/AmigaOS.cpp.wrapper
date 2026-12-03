//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "Library.hpp"

#include <aros/inquire.h>
#include <proto/aros.h>
#include <stdexcept>

#ifdef TRACE_AMIGAOS
#include "amiga_std_light/iostream.hpp"
#endif

namespace AOS::Aros
{
    ArosInfo Library::GetArosInfo()
    {
        IPTR version = 0;
        IPTR releaseMajor = 0;
        IPTR releaseMinor = 0;
        IPTR releaseDate = 0;
        IPTR abiMajor = 0;
        STRPTR buildDate = nullptr;
        STRPTR variant = nullptr;
        STRPTR architecture = nullptr;

        TagsScope generalTags({
            { AI_ArosVersion, static_cast<const void *>(&version) },
            { AI_ArosReleaseMajor, static_cast<const void *>(&releaseMajor) },
            { AI_ArosReleaseMinor, static_cast<const void *>(&releaseMinor) },
            { AI_ArosReleaseDate, static_cast<const void *>(&releaseDate) },
            { AI_ArosBuildDate, static_cast<const void *>(&buildDate) },
            { AI_ArosVariant, static_cast<const void *>(&variant) },
            { AI_ArosArchitecture, static_cast<const void *>(&architecture) },
            { AI_ArosABIMajor, static_cast<const void *>(&abiMajor) },
        });

        if (libArosInquire(generalTags) != 0)
            throw std::runtime_error("ArosInquireA failed to query general AROS information");

        ArosInfo info;
        info.version = static_cast<std::uint32_t>(version);
        info.releaseMajor = static_cast<std::uint32_t>(releaseMajor);
        info.releaseMinor = static_cast<std::uint32_t>(releaseMinor);
        info.releaseDate = static_cast<std::int32_t>(releaseDate);
        info.abiMajor = static_cast<std::int32_t>(abiMajor);

        if (buildDate != nullptr)
            info.buildDate = std::string { buildDate };
        if (variant != nullptr)
            info.variant = std::string { variant };
        if (architecture != nullptr)
            info.architecture = std::string { architecture };

        APTR kickstartBase = nullptr;
        UWORD kickstartVersion = 0;
        UWORD kickstartRevision = 0;
        TagsScope nativeTags({
            { AI_KickstartBase, static_cast<const void *>(&kickstartBase) },
            { AI_KickstartVersion, static_cast<const void *>(&kickstartVersion) },
            { AI_KickstartRevision, static_cast<const void *>(&kickstartRevision) },
        });

        if (libArosInquire(nativeTags) == 0)
        {
            info.kickstartBase = kickstartBase;
            info.kickstartVersion = static_cast<std::uint16_t>(kickstartVersion);
            info.kickstartRevision = static_cast<std::uint16_t>(kickstartRevision);
        }

        ULONG kickstartSize = 0;
        TagsScope kickstartSizeTag({ { AI_KickstartSize, static_cast<const void *>(&kickstartSize) } });
        if (libArosInquire(kickstartSizeTag) == 0)
            info.kickstartSize = static_cast<std::uint32_t>(kickstartSize);

        return info;
    }

    ULONG Library::libArosInquire(const TagsScope &tags) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "()" << std::endl << "Tags: " << tags.toString() << std::endl;
#endif
        return ArosInquireA(tags.tagItems());
    }
}