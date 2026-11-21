#pragma once
#include <windows.h>
namespace Stub {
struct Folded { void ZeroDwords_4_8(); };
}
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}
namespace TwoDimArrayCache {
class Entry {
public:
    Entry() { ((Stub::Folded*)this)->ZeroDwords_4_8(); }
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

