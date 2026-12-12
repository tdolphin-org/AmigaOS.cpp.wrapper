//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#pragma once

#include <std/optional.hpp>

#include <dos/dos.h>
#include <cstddef>
#include <string>

#undef Close
#undef Read

namespace AOS::Dos
{
    enum class OpenMode
    {
        /// @brief existing file read/write positioned at beginning of file
        OldFile = MODE_OLDFILE,
        /// @brief freshly created file (delete old file) read/write, exclusive lock
        NewFile = MODE_NEWFILE,
        /// @brief old file w/shared lock, creates file if doesn't exist
        ReadWrite = MODE_READWRITE
    };

    class FileHandleScope
    {
        BPTR mFileHandle;

      public:
        FileHandleScope(const std::string &name, const enum OpenMode openMode, bool exceptionOnError = true);
        ~FileHandleScope();

        /// @brief invalidate handler, no close on destructor
        void Invalidate();
        /// @brief close handler and invalidate, no close on destructor
        void Close();

        /// @brief write to file handle
        /// @param buffer pointer to buffer to write
        /// @param length number of bytes to write
        /// @return number of bytes written, or an empty optional on error
        std::optional<std::size_t> Write(const void *buffer, const std::size_t length);
        /// @brief read from file handle
        /// @param buffer destination buffer
        /// @param length maximum number of bytes to read
        /// @return number of bytes read (0 at end of file), or an empty optional on error
        std::optional<std::size_t> Read(void *buffer, const std::size_t length);

        BPTR fileHandle()
        {
            return mFileHandle;
        }
    };
}
