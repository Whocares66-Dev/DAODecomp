// Candidate for 0x007E5F10 CCAreaOfEffectObject::CCAreaOfEffectObject.

namespace EC {
class WorldTimer {
public:
    void WorldTime(int* day, unsigned int* ms);
};
}

class AIMaster {
public:
    int SetAILevel(void* object, unsigned int level);
};

class CClientExoApp {
public:
    int pad0[0xd4 / 4];
    EC::WorldTimer* worldTimer;
    int pad1[(0x1ac - 0xd8) / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int DAT_00b5940c;

class CCObject {
public:
    CCObject(int type, unsigned int id);
    virtual ~CCObject();
    char pad0[0x440 - 4];
    void SetVisible(int visible);
};

// Stand-in for the std::vector member: 16 bytes, non-trivial destructor.
class StampedCells {
public:
    StampedCells(unsigned int n);
    int pad[4];
    ~StampedCells();
};

class CCAreaOfEffectObject;

// Inline-constructed member: stores the secondary vftables (no dtor, no EH state).
class VptrSet {
public:
    inline VptrSet(CCAreaOfEffectObject* o);
    int pad;
};

class CCAreaOfEffectObject : public CCObject {
public:
    static char vftable[];
    static char vftable_at_18[];
    static char vftable_at_20[];
    static char vftable_at_34[];
    static char vftable_at_38[];
    static char vftable_at_70[];
    CCAreaOfEffectObject(unsigned int id);
    virtual void AIUpdate(float arg);
    VptrSet vptrs;
    char pad0[0x4a4 - 0x444];
    int stationary;
    char pad1[0x4d8 - 0x4a8];
    bool heartbeatPending;
    unsigned int flags;
    StampedCells stampedGridCells;
};

inline VptrSet::VptrSet(CCAreaOfEffectObject* o)
{
    *(void**)((char*)o + 0x18) = (void*)CCAreaOfEffectObject::vftable_at_18;
    *(void**)((char*)o + 0x20) = (void*)CCAreaOfEffectObject::vftable_at_20;
    *(void**)((char*)o + 0x34) = (void*)CCAreaOfEffectObject::vftable_at_34;
    *(void**)((char*)o + 0x38) = (void*)CCAreaOfEffectObject::vftable_at_38;
    *(void**)((char*)o + 0x70) = (void*)CCAreaOfEffectObject::vftable_at_70;
}

// FUNCTION: 0x007E5F10
CCAreaOfEffectObject::CCAreaOfEffectObject(unsigned int id)
    : CCObject(0xc, id), vptrs(this), stationary(0), heartbeatPending(true), stampedGridCells(0)
{
    int day;
    g_clientExoApp->worldTimer->WorldTime(&day, &id);
    *(float*)((char*)this + 0x468) = 0.0f;
    *(unsigned char*)((char*)this + 0x483) = 0;
    *(float*)((char*)this + 0x46c) = 0.0f;
    *(float*)((char*)this + 0x470) = 0.0f;
    {
        unsigned char* pb = (unsigned char*)this + 0x480;
        int* pd = (int*)((char*)this + 0x44c);
        int n = 3;
        do {
            *pb = 0;
            pd[3] = 0;
            *pd = 0;
            pd = pd + 1;
            pb = pb + 1;
            n = n - 1;
        } while (n != 0);
    }
    *(int*)((char*)this + 0x440) = 0;
    *(int*)((char*)this + 0x474) = 0;
    *(int*)((char*)this + 0x478) = 0;
    *(int*)((char*)this + 0x464) = 0;
    *(int*)((char*)this + 0x47c) = 0;
    *(int*)((char*)this + 0x484) = 0;
    *(int*)((char*)this + 0x488) = 0;
    *(int*)((char*)this + 0x448) = 0;
    *(int*)((char*)this + 0x48c) = 0;
    *(int*)((char*)this + 0x444) = 0;
    *(int*)((char*)this + 0x490) = 0;
    *(int*)((char*)this + 0x494) = 0;
    *(int*)((char*)this + 0x498) = 0;
    *(int*)((char*)this + 0x4a8) = -1;
    *(unsigned int*)((char*)this + 0x4b0) = DAT_00b5940c;
    *(unsigned int*)((char*)this + 0x4b4) = DAT_00b5940c;
    *(unsigned int*)((char*)this + 0x4ac) = DAT_00b5940c;
    *(int*)((char*)this + 0x4c8) = 0;
    *(int*)((char*)this + 0x4b8) = 0;
    *(unsigned char*)((char*)this + 0x4bc) = 3;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
    ((CCObject*)this)->SetVisible(1);
    *(int*)((char*)this + 0x4c0) = 0;
    *(int*)((char*)this + 0x4c4) = 0;
    *(int*)((char*)this + 0x4d4) = 0;
    *(int*)((char*)this + 0x49c) = -1;
    this->flags = 0;
}
