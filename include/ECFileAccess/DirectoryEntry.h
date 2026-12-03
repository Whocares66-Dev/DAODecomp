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
