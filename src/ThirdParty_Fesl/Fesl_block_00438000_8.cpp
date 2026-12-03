// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <string.h>

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
AttributeMap::iterator eastl::lower_bound(AttributeMap::iterator, AttributeMap::iterator, const eastl::string &,
                                          AttributeMap::value_compare);

template <> inline AttributeMap::iterator AttributeMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

struct AwardRecordSource;
class AwardHistoryEntry
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
    int count;
    char second[32], first[32];

  public:
    AwardHistoryEntry(const AwardRecordSource &source);
};

class FeslObjectImpl
{
    char pad[0x80];
    eastl::list<Fesl::AwardHistoryRecord> list;

  public:
    void FUN_00438C30(Fesl::TxnPacket *, int);
};

static __forceinline void NotifyHistoryResult(void *self, unsigned status)
{
    Fesl::AchievementManagerImpl *service = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    unsigned code = service->TranslateError(status);
    Fesl::AchievementManagerImpl *notify = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    notify->callbacks.Notify2(
        (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf0C), (int)self, code);
}

// From src/ThirdParty_Fesl/0x00438C30_FUN_00438C30.cpp
// Reads records into the list and invokes the registered callback.
// FUNCTION: 0x00438C30
void FeslObjectImpl::FUN_00438C30(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextGroupHistory(&record))
        {
            do
            {
                AwardHistoryEntry value(*reinterpret_cast<const AwardRecordSource *>(&record));
                list.push_back(*reinterpret_cast<const Fesl::AwardHistoryRecord *>(&value));
            } while (flag.ReadNextGroupHistory(&record));
        }
        NotifyHistoryResult(this, 0);
    }
    else
    {
        NotifyHistoryResult(this, owner->GetStatus());
    }
}

// From src/ThirdParty_Fesl/0x00439950_FUN_00439950.cpp
// Looks up a key and copies its associated string.
// FUNCTION: 0x00439950
bool Fesl::AttributedRecord::GetAttribute(const char *key, char *output, unsigned size)
{
    eastl::string str(key);
    AttributeMap::iterator result = attributes.find(str);
    if (result == attributes.end())
    {
        strncpy(output, "", size);
        return false;
    }
    if (!result->second.begin())
        *output = 0;
    else
        strncpy(output, result->second.begin(), size);
    return true;
}
