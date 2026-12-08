#pragma once
#define DAO_ECLIST_DIRECTORY_ENTRY_SPECIALIZED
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

    ~ECList();
    explicit ECList(ECFileAccess::DirectoryEntry fallback = ECFileAccess::DirectoryEntry());

    __declspec(noalias) ECFileAccess::DirectoryEntry *GetNext(Cursor *cursor);
    ECFileAccess::DirectoryEntry &front(); // 0x00645630
    __declspec(noalias) ECFileAccess::DirectoryEntry *front(Cursor *cursor);
    ECFileAccess::DirectoryEntry &ValueOrDefault(Cursor *cursor); // 0x004CEEA0

    ECFileAccess::DirectoryEntry defaultValue;
};
} // namespace ECBase
