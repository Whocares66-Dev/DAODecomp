#pragma once
#include <windows.h>
#include "VC8StringOperations.h"
#include "../TwoDimArrayCache/Entry.h"

namespace ProjectileCache {
class ProjectileEntry : public TwoDimArrayCache::Entry {
public:
    ProjectileEntry();
    virtual ~ProjectileEntry();
    virtual void Load();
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

