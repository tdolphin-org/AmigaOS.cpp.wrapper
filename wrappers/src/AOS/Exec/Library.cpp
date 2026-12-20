//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "Library.hpp"

#include "Core/ToString.hpp"

#ifdef __MORPHOS__
#include <exec/execbase.h>
#endif
#include <proto/exec.h>

// The SDK inline headerscripts (SDK inline) declare AddLibrary()/RemLibrary() via the
// LP1NR macro using an unqualified `struct Library` which, inside namespace AOS::Exec,
// resolves to the wrapper class AOS::Exec::Library instead of the global Exec struct.
// Undef so the call binds to the real prototype in star-type (struct ::Library *).
#ifdef AddLibrary
#undef AddLibrary
#endif
#ifdef RemLibrary
#undef RemLibrary
#endif

namespace AOS::Exec
{
    std::string Library::GetVersion() noexcept
    {
        if (SysBase)
            return std::to_string(SysBase->LibNode.lib_Version) + "." + std::to_string(SysBase->LibNode.lib_Revision);
        else
            return { };
    }

    std::string Library::CurrentTaskPid()
    {
        auto task = FindTask((char *)nullptr);
        return ToString::FromDataPointer(task);
    }

    std::vector<NodeInfo> Library::GetAllResourceNodeNames() noexcept
    {
        struct List *list = &SysBase->ResourceList;

        std::vector<NodeInfo> result;

        Forbid();
        for (struct Node *node = list->lh_Head; node->ln_Succ; node = node->ln_Succ)
            if (node->ln_Name)
                result.push_back({ node->ln_Name, std::nullopt, (NT_Type)node->ln_Type });
        Permit();

        return result;
    }

    std::vector<NodeInfo> Library::GetAllLibraryNodeNames() noexcept
    {
        struct ::Library *lib;
        struct List *list = &SysBase->LibList;

        std::vector<NodeInfo> result;

        Forbid();
        for (struct Node *node = list->lh_Head; node->ln_Succ; node = node->ln_Succ)
        {
            lib = (struct ::Library *)node;
            if (lib->lib_Node.ln_Name)
                result.push_back({ lib->lib_Node.ln_Name, std::to_string(lib->lib_Version) + "." + std::to_string(lib->lib_Revision),
                                   (NT_Type)lib->lib_Node.ln_Type });
        }
        Permit();

        return result;
    }

    std::vector<NodeInfo> Library::GetAllDeviceNodeNames() noexcept
    {
        struct ::Device *device;
        struct List *list = &SysBase->DeviceList;

        std::vector<NodeInfo> result;

        Forbid();
        for (struct Node *node = list->lh_Head; node->ln_Succ; node = node->ln_Succ)
        {
            device = (struct ::Device *)node;
            result.push_back({ device->dd_Library.lib_Node.ln_Name ? device->dd_Library.lib_Node.ln_Name : "",
                               std::to_string(device->dd_Library.lib_Version) + "." + std::to_string(device->dd_Library.lib_Revision),
                               (NT_Type)device->dd_Library.lib_Node.ln_Type });
        }
        Permit();

        return result;
    }

    void Library::libForbid() noexcept
    {
        Forbid();
    }

    void Library::libPermit() noexcept
    {
        Permit();
    }

    struct ::Task *Library::libFindTask() noexcept
    {
        return FindTask((char *)nullptr);
    }

    struct ::Task *Library::libFindTask(const std::string &name) noexcept
    {
        return FindTask(name.c_str());
    }

    unsigned long Library::libAvailMem(const enum MEMF_Type type, const enum MEMF_Avail avail) noexcept
    {
        return AvailMem((unsigned long)type | (unsigned long)avail);
    }

    void Library::libCopyMem(void *const source, void *dest, uint32_t size) noexcept
    {
        CopyMem(source, dest, size);
    }

    void Library::libCopyMemQuick(uint32_t *source, uint32_t *dest, uint32_t size) noexcept
    {
        CopyMemQuick(source, dest, size);
    }

    struct Resident *Library::libFindResident(const std::string &name) noexcept
    {
#ifdef __AROS__
        return FindResident((const UBYTE *)name.c_str());
#else
        return FindResident(name.c_str());
#endif
    }

    struct MsgPort *Library::libFindPort(const std::string &name) noexcept
    {
        if (!name.empty())
            return FindPort(name.c_str());
        return nullptr;
    }

    void Library::libPutMsg(struct MsgPort &port, struct Message &message) noexcept
    {
        PutMsg(&port, &message);
    }

    struct Message *Library::libGetMsg(struct MsgPort &port) noexcept
    {
        return GetMsg(&port);
    }

    struct Message *Library::libWaitPort(struct MsgPort &port) noexcept
    {
        return WaitPort(&port);
    }

    void Library::libAddLibrary(struct ::Library *const library)
    {
        AddLibrary(const_cast<struct ::Library *>(library));
    }

    void Library::libRemLibrary(struct ::Library *const library)
    {
        RemLibrary(const_cast<struct ::Library *>(library));
    }

    MEMF_Type Library::libTypeOfMem(void *const address) noexcept
    {
        return static_cast<MEMF_Type>(TypeOfMem(address));
    }

#ifdef __MORPHOS__

    std::vector<CPUInfo> Library::GetAllCPUs() noexcept
    {
        std::vector<CPUInfo> result;

        for (unsigned long i = 0; i < libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::CPUCOUNT); i++)
        {
            result.push_back({
                i,
                libNewGetSystemAttrsAsString(SYSTEMINFOTYPE::CPUFAMILYNAME, i),
                libNewGetSystemAttrsAsString(SYSTEMINFOTYPE::CPUNAME, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_CPUVERSION, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_CPUREVISION, i),
                libNewGetSystemAttrsAsUnsignedLongLong(SYSTEMINFOTYPE::PPC_CPUCLOCK, i),
                libNewGetSystemAttrsAsUnsignedLongLong(SYSTEMINFOTYPE::PPC_BUSCLOCK, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_ICACHEL1SIZE, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_DCACHEL1SIZE, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_ICACHEL2SIZE, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_DCACHEL2SIZE, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_ICACHEL3SIZE, i),
                libNewGetSystemAttrsAsUnsignedLong(SYSTEMINFOTYPE::PPC_DCACHEL3SIZE, i),
                libNewGetSystemAttrsAsBool(SYSTEMINFOTYPE::PPC_FPU, i),
                libNewGetSystemAttrsAsBool(SYSTEMINFOTYPE::PPC_ALTIVEC, i),
                libNewGetSystemAttrsAsBool(SYSTEMINFOTYPE::PPC_PERFMONITOR, i),
                libNewGetSystemAttrsAsBool(SYSTEMINFOTYPE::PPC_DATASTREAM, i),
            });
        }

        return result;
    }

    std::variant<std::string, unsigned long, unsigned long long, bool> Library::libNewGetSystemAttrs(const enum SYSTEMINFOTYPE type,
                                                                                                     std::optional<unsigned long> cpuIdx)
    {
        switch (type)
        {
            case SYSTEMINFOTYPE::SYSTEM:
            case SYSTEMINFOTYPE::VENDOR:
            case SYSTEMINFOTYPE::CPUFAMILYNAME:
            case SYSTEMINFOTYPE::CPUNAME:
            case SYSTEMINFOTYPE::PPC_CPUTEMP:
                return libNewGetSystemAttrsAsString(type, cpuIdx);
            case SYSTEMINFOTYPE::REGUSER:
                return libNewGetSystemAttrsAsString(type, std::nullopt);
            case SYSTEMINFOTYPE::REVISION:
            case SYSTEMINFOTYPE::MACHINE:
            case SYSTEMINFOTYPE::CPUCOUNT:
            case SYSTEMINFOTYPE::PPC_CPUVERSION:
            case SYSTEMINFOTYPE::PPC_CPUREVISION:
            case SYSTEMINFOTYPE::PPC_FPU:
            case SYSTEMINFOTYPE::PPC_ALTIVEC:
            case SYSTEMINFOTYPE::PPC_PERFMONITOR:
            case SYSTEMINFOTYPE::PPC_DATASTREAM:
            case SYSTEMINFOTYPE::PPC_ICACHEL1SIZE:
            case SYSTEMINFOTYPE::PPC_DCACHEL1SIZE:
            case SYSTEMINFOTYPE::PPC_ICACHEL2SIZE:
            case SYSTEMINFOTYPE::PPC_DCACHEL2SIZE:
            case SYSTEMINFOTYPE::PPC_ICACHEL3SIZE:
            case SYSTEMINFOTYPE::PPC_DCACHEL3SIZE:
                return libNewGetSystemAttrsAsUnsignedLong(type, cpuIdx);
            case SYSTEMINFOTYPE::PPC_BUSCLOCK:
            case SYSTEMINFOTYPE::PPC_CPUCLOCK:
                return libNewGetSystemAttrsAsUnsignedLongLong(type, cpuIdx);
            default:
                return libNewGetSystemAttrsAsUnsignedLong(type, cpuIdx);
        }
    }

    std::string Library::libNewGetSystemAttrsAsString(const enum SYSTEMINFOTYPE type, std::optional<unsigned long> cpuIdx)
    {
        char buffer[256];
        long len = 0;

        if (cpuIdx.has_value())
        {
            struct TagItem MyTags[] = { { SYSTEMINFOTAG_CPUINDEX, cpuIdx.value() }, { TAG_END, 0 } };
            len = NewGetSystemAttrsA(buffer, sizeof(buffer) - 1, (unsigned long)type, MyTags);
        }
        else
        {
            struct TagItem MyTags[] = { { TAG_END, 0 } };
            len = NewGetSystemAttrsA(buffer, sizeof(buffer) - 1, (unsigned long)type, MyTags);
        }

        if (len <= 0)
            return { };
        buffer[len] = '\0';

        return std::string(buffer);
    }

    bool Library::libNewGetSystemAttrsAsBool(const enum SYSTEMINFOTYPE type, std::optional<unsigned long> cpuIdx)
    {
        return libNewGetSystemAttrsAsUnsignedLong(type, cpuIdx) != 0;
    }

    unsigned long Library::libNewGetSystemAttrsAsUnsignedLong(const enum SYSTEMINFOTYPE type, std::optional<unsigned long> cpuIdx)
    {
        unsigned long result = 0;
        if (cpuIdx.has_value())
        {
            struct TagItem MyTags[] = { { SYSTEMINFOTAG_CPUINDEX, cpuIdx.value() }, { TAG_END, 0 } };
            NewGetSystemAttrsA(&result, sizeof(result), (unsigned long)type, MyTags);
        }
        else
        {
            struct TagItem MyTags[] = { { TAG_END, 0 } };
            NewGetSystemAttrsA(&result, sizeof(result), (unsigned long)type, MyTags);
        }

        return result;
    }

    unsigned long long Library::libNewGetSystemAttrsAsUnsignedLongLong(const enum SYSTEMINFOTYPE type, std::optional<unsigned long> cpuIdx)
    {
        unsigned long long result = 0;
        if (cpuIdx.has_value())
        {
            struct TagItem MyTags[] = { { SYSTEMINFOTAG_CPUINDEX, cpuIdx.value() }, { TAG_END, 0 } };
            NewGetSystemAttrsA(&result, sizeof(result), (unsigned long)type, MyTags);
        }
        else
        {
            struct TagItem MyTags[] = { { TAG_END, 0 } };
            NewGetSystemAttrsA(&result, sizeof(result), (unsigned long)type, MyTags);
        }

        return result;
    }

#endif
}
