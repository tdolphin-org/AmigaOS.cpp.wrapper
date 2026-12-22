//
//  AmigaOS C++ wrapper
//
//  (c) 2024-2026 TDolphin
//

#include "LockScope.hpp"

#include <proto/dos.h>
#include <stdexcept>

#undef NameFromLock

namespace AOS::Dos
{
    LockScope::LockScope(const std::string &name, bool exceptionOnError)
      : mpLock(0L)
      , mExamineResult(false)
      , mFileInfoBlockScope(DOS_FIB)
      , mIsFile(false)
      , mIsDrawer(false)
      , mIsEmpty(false)
      , mName(name)
    {
        if (mName.empty())
        {
            if (exceptionOnError)
            {
                auto error = std::string { __PRETTY_FUNCTION__ } + " name is empty!";
                throw std::runtime_error(error);
            }

            return;
        }

        mpLock = Lock(mName.c_str(), SHARED_LOCK);
        if (mpLock == 0)
        {
            if (exceptionOnError)
            {
                auto error = std::string { __PRETTY_FUNCTION__ } + " Lock(\"" + name + "\", SHARED_LOCK) failed!";
                throw std::runtime_error(error);
            }

            return;
        }

        mExamineResult = Examine(mpLock, mFileInfoBlockScope.fileInfoBlock());
        if (!mExamineResult)
        {
            if (exceptionOnError)
            {
                // destructor is not called when constructor throws, so release the lock here
                UnLock(mpLock);
                mpLock = 0;

                auto error = std::string { __PRETTY_FUNCTION__ } + " Examine(..) failed!";
                throw std::runtime_error(error);
            }

            return;
        }

        mIsFile = mFileInfoBlockScope.fileInfoBlock()->fib_DirEntryType < 0;
        mIsDrawer = mFileInfoBlockScope.fileInfoBlock()->fib_DirEntryType > 0;

        if (isFile())
            mIsEmpty = mFileInfoBlockScope.fileInfoBlock()->fib_Size == 0;
        else if (isDrawer())
            mIsEmpty = !ExNext(mpLock, mFileInfoBlockScope.fileInfoBlock());
    }

    LockScope::LockScope(const BPTR pLock, bool exceptionOnError)
      : mpLock(pLock)
      , mExamineResult(false)
      , mFileInfoBlockScope(DOS_FIB)
      , mIsFile(false)
      , mIsDrawer(false)
      , mIsEmpty(false)
    {
        if (mpLock == 0)
        {
            if (exceptionOnError)
            {
                auto error = std::string { __PRETTY_FUNCTION__ } + " pointer to lock is null!";
                throw std::runtime_error(error);
            }

            return;
        }

        mExamineResult = Examine(mpLock, mFileInfoBlockScope.fileInfoBlock());
        if (!mExamineResult)
        {
            if (exceptionOnError)
            {
                // destructor is not called when constructor throws, so release the lock here
                UnLock(mpLock);
                mpLock = 0;

                auto error = std::string { __PRETTY_FUNCTION__ } + " Examine(..) failed!";
                throw std::runtime_error(error);
            }

            return;
        }

        mIsFile = mFileInfoBlockScope.fileInfoBlock()->fib_DirEntryType < 0;
        mIsDrawer = mFileInfoBlockScope.fileInfoBlock()->fib_DirEntryType > 0;

        if (isFile())
            mIsEmpty = mFileInfoBlockScope.fileInfoBlock()->fib_Size == 0;
        else if (isDrawer())
            mIsEmpty = !ExNext(mpLock, mFileInfoBlockScope.fileInfoBlock());
    }

    LockScope::~LockScope()
    {
        if (mpLock)
            UnLock(mpLock);
    }

    void LockScope::Invalidate()
    {
        mpLock = (BPTR) nullptr;
    }

    std::optional<std::string> LockScope::NameFromLock() const
    {
        if (mpLock == 0)
            return std::nullopt;

        char buffer[512];
        if (::NameFromLock(mpLock, buffer, sizeof(buffer)) == 0) // 0 means error
            return std::nullopt;

        return std::string(buffer);
    }
}
