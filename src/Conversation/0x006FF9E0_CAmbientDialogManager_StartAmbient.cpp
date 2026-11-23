#include <string>
#define DAO_ADOPT_AREA_LOAD_TYPES
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "AmbientDialogEntry.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef DAO_ADOPT_AREA_LOAD_TYPES
namespace stdext {
template<class K, class V>
struct hash_map {
    void insert(void* result, const void* value);
};
}

class TimeSource {
public:
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual double GetTime();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb4];
    TimeSource* timeSource;
};

void* operator_new(unsigned int size);

__forceinline double NowFrom(EclipseGame* game)
{
    return game->timeSource->GetTime();
}

class CAmbientDialogManager {
public:
    void StartAmbient(int ownerId, void* conversation, bool flag);
    void Clear(int id, bool flag, int unk);

    int unk0;
    stdext::hash_map<unsigned int, int> entries;
};

// FUNCTION: 0x006FF9E0
void CAmbientDialogManager::StartAmbient(int ownerId, void* conversation, bool flag)
{
    int result[3];
    Clear(ownerId, false, 0);
    AmbientDialogEntry* entry = new AmbientDialogEntry(ownerId, conversation, NowFrom(EclipseGame::Get()));
    entry->projectLoaded = flag;
    struct { unsigned int key; AmbientDialogEntry* value; } pair;
    pair.key = ownerId;
    pair.value = entry;
    entries.insert(result, &pair);
}
