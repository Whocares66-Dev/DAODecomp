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
} // namespace ECFileAccess

#if defined(DAO_ECLIST_DEFINED) && !defined(DAO_ECLIST_DIRECTORY_ENTRY_SPECIALIZED)
namespace ECBase
{
template <> inline __declspec(noinline) ECList<ECFileAccess::DirectoryEntry>::~ECList()
{
}
} // namespace ECBase
#endif
