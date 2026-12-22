//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "Library.hpp"

#include "AOS/Exec/Library.hpp"
#include "AOS/Exec/MemScope.hpp"
#include "Core/Random.hpp"
#include "Core/StringUtils.hpp"
#include "LockDosListScope.hpp"
#include "LockScope.hpp"

#include "amiga_std_light/iostream.hpp"
#include <dos/datetime.h>
#include <limits>
#include <proto/dos.h>
#include <stdexcept>

namespace AOS::Dos
{
    namespace
    {
        constexpr std::uint64_t ticksPerSecond = 50;
        constexpr std::uint64_t ticksPerMinute = 60 * ticksPerSecond;
        constexpr std::uint64_t ticksPerDay = 24 * 60 * ticksPerMinute;

        std::string dateStampToString(const LONG days, const LONG minutes, const LONG ticks, const DateFormat format)
        {
            struct DateTime dateTime { };
            dateTime.dat_Stamp.ds_Days = days;
            dateTime.dat_Stamp.ds_Minute = minutes;
            dateTime.dat_Stamp.ds_Tick = ticks;
            dateTime.dat_Format = static_cast<UBYTE>(format);

            UBYTE dateBuffer[LEN_DATSTRING] = { };
            dateTime.dat_StrDate = reinterpret_cast<decltype(dateTime.dat_StrDate)>(dateBuffer);
            if (DateToStr(&dateTime) == FALSE)
                throw std::out_of_range("DateToStr could not format the date");

            return reinterpret_cast<const char *>(dateBuffer);
        }
    }

    Process *Library::FindProcess() noexcept
    {
        auto pTask = Exec::Library::libFindTask();
        if (pTask != nullptr && pTask->tc_Node.ln_Type == NT_PROCESS)
            return (Process *)pTask;
        return nullptr;
    }

    Process *Library::FindProcess(const std::string &name) noexcept
    {
        auto pTask = Exec::Library::libFindTask(name);
        if (pTask != nullptr && pTask->tc_Node.ln_Type == NT_PROCESS)
            return (Process *)pTask;
        return nullptr;
    }

    CommandLineInterface *Library::libCli() noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "()" << std::endl;
#endif

        // check if it is process
        if (Library::FindProcess() == nullptr)
            return nullptr;

        return Cli();
    }

    std::string Library::libNameFromLock(BPTR lock) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "()" << std::endl;
#endif

        char buffer[512];
        if (NameFromLock(lock, buffer, sizeof(buffer)))
            return buffer;

        return { };
    }

    std::string Library::libDateToStrForTicks(const std::uint64_t totalTicks, const DateFormat format)
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << totalTicks << ")" << std::endl;
#endif

        const std::uint64_t days = totalTicks / ticksPerDay;
        if (days > static_cast<std::uint64_t>(std::numeric_limits<LONG>::max()))
            throw std::out_of_range("totalTicks is outside the DateStamp range");

        const std::uint64_t ticksToday = totalTicks % ticksPerDay;
        return dateStampToString(static_cast<LONG>(days), static_cast<LONG>(ticksToday / ticksPerMinute),
                                 static_cast<LONG>(ticksToday % ticksPerMinute), format);
    }

    std::string Library::libDateToStrForDays(const std::int32_t daysSinceEpoch, const DateFormat format)
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << daysSinceEpoch << ")" << std::endl;
#endif

        if (daysSinceEpoch < 0)
            throw std::out_of_range("daysSinceEpoch must not be negative");

        return dateStampToString(static_cast<LONG>(daysSinceEpoch), 0, 0, format);
    }

    BPTR Library::libCreateDir(const std::string &name) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << name << ")" << std::endl;
#endif

        return CreateDir(name.c_str());
    }

    bool Library::libDeleteFile(const std::string &fileName) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << fileName << ")" << std::endl;
#endif

        return DeleteFile(fileName.c_str()) == TRUE;
    }

    bool Library::libRename(const std::string &oldName, std::string &newName) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << oldName << "," << newName << ")" << std::endl;
#endif

        return Rename(oldName.c_str(), newName.c_str()) == TRUE;
    }

    std::string Library::libGetCurrentDirName() noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << std::endl;
#endif
        const unsigned int len = 256;
        char buffer[len];

        if (!GetCurrentDirName(buffer, len))
            return { };
        buffer[len - 1] = '\0';

        return buffer;
    }

    std::vector<std::string> Library::libExAll(const std::string &path, const std::string &pattern /*= ""*/,
                                               const bool files /*= true*/) noexcept
    {
#ifdef TRACE_AMIGAOS
        std::cout << __PRETTY_FUNCTION__ << "(" << path << "," << pattern << ")" << std::endl;
#endif

        std::vector<std::string> result;

        LockScope lockScope(path, false);

        if (lockScope.isValid())
        {
            try
            {
                AOS::Exec::MemScope buffer(16 * 1024);
                DosObjectScope dosObjectScope(DOS_EXALLCONTROL);

                // buffer for possible ParsePatternNoCase()
                // http://amigadev.elowar.com/read/ADCD_2.1/Includes_and_Autodocs_3._guide/node019C.html
                AOS::Exec::MemScope matchBuffer(pattern.empty() ? 0 : pattern.length() * 2 + 2);
                if (!pattern.empty())
                {
#ifdef __AROS__
                    ParsePatternNoCase(pattern.c_str(), (char *)matchBuffer.mem(), matchBuffer.size());
#else
                    ParsePatternNoCase((char *)pattern.c_str(), (UBYTE *)matchBuffer.mem(), matchBuffer.size());
#endif
                    dosObjectScope.exAllControl()->eac_MatchString = (decltype(ExAllControl::eac_MatchString))matchBuffer.mem();
                }

                ExAll(lockScope.lock(), (struct ExAllData *)buffer.mem(), buffer.size(), ED_TYPE, dosObjectScope.exAllControl());
                if (dosObjectScope.exAllControl()->eac_Entries != 0)
                {
                    for (auto exAllData = (struct ExAllData *)buffer.mem(); exAllData != nullptr; exAllData = exAllData->ed_Next)
                        if ((files && exAllData->ed_Type < 0) || (!files && exAllData->ed_Type >= 0))
                            result.push_back((char *)exAllData->ed_Name);
                }
            }
            catch (const std::exception &e)
            {
                std::cerr << e.what() << '\n';
            }
        }

        return result;
    }

    DosList *Library::libFindDosEntry(const std::string &name, const unsigned long flags) noexcept
    {
        LockDosListScope lockDosListScope(flags | LDF_READ);

        auto lockDosList = lockDosListScope.lockDosList();

        return lockDosList ? FindDosEntry(lockDosList, name.c_str(), flags) : nullptr;
    }

    bool Library::libAssignAdd(const std::string &name, const std::string &path) noexcept
    {
        LockScope lockScope(path, false);
        if (!lockScope.isValid())
            return false;

        auto result = AssignAdd(name.c_str(), lockScope.lock());
        if (result == FALSE)
            return false;

        lockScope.Invalidate();

        return true;
    }

    std::optional<std::string> Library::libAddPart(const std::string &path, const std::string &part) noexcept
    {
        char buffer[512];
        if (path.length() + 1 > sizeof(buffer))
            return std::nullopt;

        AOS::Exec::Library::libCopyMem(const_cast<char *>(path.c_str()), buffer, path.length() + 1);
        if (AddPart(buffer, part.c_str(), sizeof(buffer)))
            return std::optional<std::string>(buffer);

        return std::nullopt;
    }

    std::string Library::libFilePart(const std::string &path) noexcept
    {
        auto filePart = FilePart(path.c_str());
        return std::string(filePart);
    }

    std::optional<std::string> Library::libGetVar(const std::string &name, const enum AOS::Dos::GVF type) noexcept
    {
        char buffer[256];

        auto result = GetVar(name.c_str(), buffer, sizeof(buffer), (unsigned long)type);
        if (result >= 0)
            return std::optional<std::string>(buffer);

        /// -1 indicates that the variable was not defined

        return std::nullopt;
    }
}
