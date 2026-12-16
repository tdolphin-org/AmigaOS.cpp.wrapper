//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include <string>

namespace PCI
{
    class IdDatabase
    {
      public:
        /// @brief get the vendor name for a PCI vendor ID
        /// @return the vendor name, or "Unknown" if the ID is not in the database
        static std::string GetVendorName(const unsigned long vendorId);

        /// @brief get the name for a PCI base class ID
        /// @return the class name, or "Unknown" if the ID is not in the database
        static std::string GetClassName(const unsigned long classId);

        /// @brief load the device database from DEVS:pci.ids if it is not already loaded
        /// @return true if the cache is loaded, or false if the file could not be read
        static bool LoadDeviceCache();

        /// @brief get the device name from DEVS:pci.ids
        /// @return the device name, or "Unknown" if the file or ID is not available
        static std::string GetDeviceName(const unsigned long vendorId, const unsigned long deviceId);
    };
}
