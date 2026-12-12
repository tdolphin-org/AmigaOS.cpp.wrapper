//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "FileHandleScope.hpp"

#include <proto/dos.h>
#include <limits>
#include <stdexcept>

#undef Close
#undef Read
#undef Write

namespace AOS::Dos
{
    FileHandleScope::FileHandleScope(const std::string &name, const enum OpenMode openMode, bool exceptionOnError)
    {
        mFileHandle = Open(name.c_str(), (long)openMode);
        if (exceptionOnError && !mFileHandle)
        {
            std::string error
                = std::string { __PRETTY_FUNCTION__ } + " Open(" + name + "," + std::to_string((unsigned long)openMode) + ") failed!";
            throw std::runtime_error(error);
        }
    }

    FileHandleScope::~FileHandleScope()
    {
        if (mFileHandle)
            ::Close(mFileHandle);
    }

    void FileHandleScope::Invalidate()
    {
        mFileHandle = (BPTR) nullptr;
    }

    void FileHandleScope::Close()
    {
        if (mFileHandle)
        {
            ::Close(mFileHandle);
            Invalidate();
        }
    }

    std::optional<std::size_t> FileHandleScope::Write(const void *buffer, const std::size_t length)
    {
        if (!mFileHandle || length > static_cast<std::size_t>(std::numeric_limits<LONG>::max()))
            return std::nullopt;

        const LONG bytesWritten = ::Write(mFileHandle, const_cast<void *>(buffer), static_cast<LONG>(length));
        if (bytesWritten < 0)
            return std::nullopt;

        return static_cast<std::size_t>(bytesWritten);
    }

    std::optional<std::size_t> FileHandleScope::Read(void *buffer, const std::size_t length)
    {
        if (!mFileHandle || length > static_cast<std::size_t>(std::numeric_limits<LONG>::max()))
            return std::nullopt;

        const LONG bytesRead = ::Read(mFileHandle, buffer, static_cast<LONG>(length));
        if (bytesRead < 0)
            return std::nullopt;

        return static_cast<std::size_t>(bytesRead);
    }
}