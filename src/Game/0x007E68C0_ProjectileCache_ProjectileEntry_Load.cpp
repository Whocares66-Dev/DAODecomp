#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class C2DASource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void GetStringByRowId(unsigned int rowId, unsigned int colId, std::wstring* out);
    virtual void GetFloatByRowId(unsigned int rowId, unsigned int colId, float* out);
    virtual void slot10();
    virtual int GetBoolByRowId(unsigned int rowId, unsigned int colId, bool* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace TwoDimArrayCache {
class Entry {
public:
    virtual ~Entry() {}
    virtual int Load() = 0;
    unsigned key;
    unsigned referenceCount;
};
}

namespace ProjectileCache {
class ProjectileEntry : public TwoDimArrayCache::Entry {
public:
    ProjectileEntry();
    virtual ~ProjectileEntry();
    virtual int Load();
    std::wstring modelName;
    float acceleration;
    float minSpeed;
    float topSpeed;
    float impactTimeout;
    bool staticCollisions;
    bool dynamicCollisions;
    bool simulation;
    bool alphaFade;
};
}

// FUNCTION: 0x007E68C0
int ProjectileCache::ProjectileEntry::Load()
{
    C2DASource* t = g_rules->gdaStore->FindTable(4);
    int result = (int)t;
    if (t != 0) {
        t->GetStringByRowId(key, 0xfd8403d5, &modelName);
        t->GetFloatByRowId(key, 0xfd480c46, &acceleration);
        t->GetFloatByRowId(key, 0xdb26d384, &minSpeed);
        t->GetFloatByRowId(key, 0xfd919690, &topSpeed);
        t->GetFloatByRowId(key, 0x796e13b, &impactTimeout);
        t->GetBoolByRowId(key, 0x73e07c85, &staticCollisions);
        t->GetBoolByRowId(key, 0x97ca5911, &dynamicCollisions);
        t->GetBoolByRowId(key, 0xa2166177, &simulation);
        result = t->GetBoolByRowId(key, 0x7217a33b, &alphaFade);
    }
    return result;
}
