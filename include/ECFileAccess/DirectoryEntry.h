#pragma once
#include "ECBase/ECString.h"

namespace ECFileAccess
{
class DirectoryEntry
{
  public:
    ECBase::ECString name;
    unsigned __int64 lastWriteTime;
    unsigned fileSize;
    char isDirectory;

    DirectoryEntry();
    bool operator<(const DirectoryEntry &other) const;
};

// Inline: the callers expand it; the one out-of-line copy (0x00401C50) is emitted by the first object in link order
// and called by DirectorySource::Empty.
inline DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}
} // namespace ECFileAccess

#if defined(DAO_ECLIST_DEFINED) && !defined(DAO_ECLIST_DIRECTORY_ENTRY_SPECIALIZED)
namespace ECBase
{
template <> inline __declspec(noinline) ECList<ECFileAccess::DirectoryEntry>::~ECList()
{
}
} // namespace ECBase
#endif
