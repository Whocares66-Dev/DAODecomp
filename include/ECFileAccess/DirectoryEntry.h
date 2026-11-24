#pragma once
#include "ECBase/ECString.h"

namespace ECFileAccess {
class DirectoryEntry {
public:
    ECBase::ECString name;
    unsigned unk1C;
    union {
        unsigned __int64 unk20;
        struct { int unk20low; int unk24; };
    };
    unsigned unk28;
    char unk2C;

    DirectoryEntry();
    bool operator<(const DirectoryEntry& other) const;
};
}
