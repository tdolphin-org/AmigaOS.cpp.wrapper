#include "CPUInfo.hpp"

namespace AOS::Processor
{
    std::string to_string(const CPUFamily family)
    {
        switch (family)
        {
            case CPUFamily::UNKNOWN:
                return "Unknown";
            case CPUFamily::CPU_60X:
                return "60x";
            case CPUFamily::CPU_7X0:
                return "7x0";
            case CPUFamily::CPU_74XX:
                return "74xx";
            case CPUFamily::CPU_4XX:
                return "4xx";
            case CPUFamily::AMD_K5:
                return "AMD K5";
            case CPUFamily::AMD_K6:
                return "AMD K6";
            case CPUFamily::AMD_K7:
                return "AMD K7";
            case CPUFamily::AMD_K8:
                return "AMD K8";
            case CPUFamily::AMD_K9:
                return "AMD K9";
            case CPUFamily::AMD_K10:
                return "AMD K10";
            case CPUFamily::INTEL_486:
                return "Intel 486";
            case CPUFamily::INTEL_PENTIUM:
                return "Intel Pentium";
            case CPUFamily::INTEL_PENTIUM_PRO:
                return "Intel Pentium Pro";
            case CPUFamily::INTEL_PENTIUM4:
                return "Intel Pentium 4";
            case CPUFamily::MOTOROLA_68000:
                return "Motorola 68000";
            case CPUFamily::ARM_3:
                return "ARM 3";
            case CPUFamily::ARM_4:
                return "ARM 4";
            case CPUFamily::ARM_4T:
                return "ARM 4T";
            case CPUFamily::ARM_5:
                return "ARM 5";
            case CPUFamily::ARM_5T:
                return "ARM 5T";
            case CPUFamily::ARM_5TE:
                return "ARM 5TE";
            case CPUFamily::ARM_5TEJ:
                return "ARM 5TEJ";
            case CPUFamily::ARM_6:
                return "ARM 6";
            case CPUFamily::ARM_7:
                return "ARM 7";
        }

        return "Unknown";
    }

    std::string to_string(const CPUFeature feature)
    {
        switch (feature)
        {
            case CPUFeature::FPU:
                return "FPU";
            case CPUFeature::ALTIVEC:
                return "AltiVec";
            case CPUFeature::VMX:
                return "VMX";
            case CPUFeature::MMX:
                return "MMX";
            case CPUFeature::MMXEXT:
                return "MMX Extended";
            case CPUFeature::D3DNOW:
                return "3DNow!";
            case CPUFeature::D3DNOWEXT:
                return "3DNow! Extended";
            case CPUFeature::SSE:
                return "SSE";
            case CPUFeature::SSE2:
                return "SSE2";
            case CPUFeature::SSE3:
                return "SSE3";
            case CPUFeature::SSSE3:
                return "SSSE3";
            case CPUFeature::SSE41:
                return "SSE4.1";
            case CPUFeature::SSE42:
                return "SSE4.2";
            case CPUFeature::SSE4A:
                return "SSE4a";
            case CPUFeature::VME:
                return "VME";
            case CPUFeature::PSE:
                return "PSE";
            case CPUFeature::PAE:
                return "PAE";
            case CPUFeature::CX8:
                return "CX8";
            case CPUFeature::APIC:
                return "APIC";
            case CPUFeature::CMOV:
                return "CMOV";
            case CPUFeature::PSE36:
                return "PSE36";
            case CPUFeature::CLFSH:
                return "CLFLUSH";
            case CPUFeature::ACPI:
                return "ACPI";
            case CPUFeature::FXSR:
                return "FXSR";
            case CPUFeature::HTT:
                return "Hyper-Threading";
            case CPUFeature::CX16:
                return "CX16";
            case CPUFeature::Virtualization:
                return "Virtualization";
            case CPUFeature::NoExecutionBit:
                return "No-execute bit";
            case CPUFeature::Mode64Bit:
                return "64-bit mode";
            case CPUFeature::MSR:
                return "MSR";
            case CPUFeature::VFP:
                return "VFP";
            case CPUFeature::VFPv3:
                return "VFPv3";
            case CPUFeature::VFPv3D16:
                return "VFPv3-D16";
            case CPUFeature::NEON:
                return "NEON";
            case CPUFeature::VFPv4:
                return "VFPv4";
            case CPUFeature::THUMB:
                return "Thumb";
            case CPUFeature::THUMBEE:
                return "ThumbEE";
            case CPUFeature::BranchPred:
                return "Branch prediction";
            case CPUFeature::SecurityExt:
                return "Security extensions";
            case CPUFeature::AMMX:
                return "AMMX";
            case CPUFeature::AVX:
                return "AVX";
            case CPUFeature::AES:
                return "AES";
            case CPUFeature::Virtualized:
                return "Virtualized";
            case CPUFeature::Count:
                break;
        }

        return "Unknown";
    }

    std::string to_string(const Endianness endianness)
    {
        switch (endianness)
        {
            case Endianness::UNKNOWN:
                return "Unknown";
            case Endianness::LE:
                return "Little Endian";
            case Endianness::BE:
                return "Big Endian";
        }

        return "Unknown";
    }

    std::string to_string(const VectorType vectorType)
    {
        switch (vectorType)
        {
            case VectorType::NONE:
                return "None";
            case VectorType::ALTIVEC:
                return "AltiVec";
            case VectorType::VMX:
                return "VMX";
            case VectorType::MMX:
                return "MMX";
            case VectorType::MMXEXT:
                return "MMX Extended";
            case VectorType::D3DNOW:
                return "3DNow!";
            case VectorType::D3DNOWEXT:
                return "3DNow! Extended";
            case VectorType::SSE:
                return "SSE";
            case VectorType::SSE2:
                return "SSE2";
            case VectorType::SSE3:
                return "SSE3";
            case VectorType::SSSE3:
                return "SSSE3";
            case VectorType::SSE41:
                return "SSE4.1";
            case VectorType::SSE42:
                return "SSE4.2";
            case VectorType::SSE4A:
                return "SSE4a";
            case VectorType::AVX:
                return "AVX";
            case VectorType::VFP:
                return "VFP";
            case VectorType::VFPv3:
                return "VFPv3";
            case VectorType::NEON:
                return "NEON";
            case VectorType::AMMX:
                return "AMMX";
        }

        return "Unknown";
    }

    std::string to_string(const ProcessorArchitecture architecture)
    {
        switch (architecture)
        {
            case ProcessorArchitecture::UNKNOWN:
                return "Unknown";
            case ProcessorArchitecture::M68K:
                return "M68K";
            case ProcessorArchitecture::PPC:
                return "PowerPC";
            case ProcessorArchitecture::X86:
                return "x86";
            case ProcessorArchitecture::ARM:
                return "ARM";
        }

        return "Unknown";
    }
}