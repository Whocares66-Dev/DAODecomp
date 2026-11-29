#pragma once
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

namespace ECBase
{
// Explicit specialization declaring 0x004CEEA0 (ValueOrDefault) for DirectorySource.cpp
// without adding a member declaration to the primary ECList<T> template in ECBase/ECList.h
// (which shifts VC8's internal symbol IDs in Store::Store and BuildPrimitiveBlueprint).
template <> class ECList<ECFileAccess::DirectoryEntry> : public std::list<ECFileAccess::DirectoryEntry>
{
  public:
    typedef std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool> Cursor;

    __forceinline ECList()
    {
    }
    ~ECList();
    explicit ECList(ECFileAccess::DirectoryEntry fallback);

    ECFileAccess::DirectoryEntry *GetNext(Cursor *cursor);
    using std::list<ECFileAccess::DirectoryEntry>::front;
    ECFileAccess::DirectoryEntry *front(Cursor *cursor);
    ECFileAccess::DirectoryEntry &ValueOrDefault(Cursor *cursor); // 0x004CEEA0

    ECFileAccess::DirectoryEntry unkC;
};
} // namespace ECBase
