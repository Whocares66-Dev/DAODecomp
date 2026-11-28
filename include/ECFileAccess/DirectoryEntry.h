#pragma once
#include "ECBase/ECString.h"

namespace ECFileAccess
{
class DirectoryEntry
{
  public:
    ECBase::ECString name;
    unsigned __int64 unk20;
    unsigned unk28;
    char unk2C;

    DirectoryEntry();
    bool operator<(const DirectoryEntry &other) const;
};
} // namespace ECFileAccess
