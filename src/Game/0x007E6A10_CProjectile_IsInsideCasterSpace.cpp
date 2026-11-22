#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// ProjectileCache.h carries an older, incomplete definition of the base.
// Keep its layout while using the complete cache declaration for GetEntry.
#define TwoDimArrayCache ProjectileCacheHeaderBase
#include "ProjectileCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

extern ProjectileCache g_projectileCache;

struct CCreature {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual float GetRadius();
};

struct CClientExoApp {
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct CProjectile {
    char pad0[0x468];
    float distanceFlown;
    char pad1[0x4a4 - 0x46c];
    int projectileRow;
    char pad2[0x4bc - 0x4a8];
    unsigned int casterId;

    bool IsInsideCasterSpace();
};

// FUNCTION: 0x007E6A10
bool CProjectile::IsInsideCasterSpace()
{
    void* row = reinterpret_cast<TwoDimArrayCache*>(&g_projectileCache)->GetEntry(projectileRow);
    if (*((char*)row + 0x3a) == 0) {
        unsigned int caster = casterId;
        CCreature* creature = g_clientExoApp->GetCreatureById(caster);
        if (creature != 0) {
            float limit = (float)(creature->GetRadius() + 1.2000000476837158);
            if (distanceFlown < limit) {
                return true;
            }
        }
    }
    return false;
}
