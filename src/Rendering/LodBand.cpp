#include "../../include/LodBand.h"

#include <map>

class Target {
public:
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
    virtual void vf48(int v);
};

class ObjPart {
public:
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
    virtual Target* vf60();
};

class CObj {
public:
    char pad0[0x70];
    ObjPart part;
};

class CClientExoApp {
public:
    CObj* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

LodEntry::LodEntry() : id(~0u), count(0), weight(0.0f), cost(0.0f) {}

bool LodEntry::IsIdSet() const
{
    return id != ~0u;
}

typedef std::map<unsigned, LodEntry> LodMap;

struct Stub {
    const LodKey* Reset_Id_0x00_Floats_0x08_0x0C();
};

struct ECMemory {
    static void operator_delete(void* p);
};

#include <stddef.h>
namespace {
typedef LodBand StdLayoutClass0;
typedef char StdOffset0_f0[offsetof(StdLayoutClass0, f0) == 0x0 ? 1 : -1];
typedef char StdOffset0_f4[offsetof(StdLayoutClass0, f4) == 0x4 ? 1 : -1];
typedef char StdOffset0_f8[offsetof(StdLayoutClass0, f8) == 0x8 ? 1 : -1];
typedef char StdOffset0_fC[offsetof(StdLayoutClass0, fC) == 0xC ? 1 : -1];
typedef char StdOffset0_f10[offsetof(StdLayoutClass0, f10) == 0x10 ? 1 : -1];
typedef char StdOffset0_unk14[offsetof(StdLayoutClass0, unk14) == 0x14 ? 1 : -1];
typedef char StdOffset0_unk18[offsetof(StdLayoutClass0, unk18) == 0x18 ? 1 : -1];
typedef char StdOffset0_tree[offsetof(StdLayoutClass0, tree) == 0x1C ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
}

// From src/Rendering/0x006182F0_LodBand_RemoveObject.cpp
// FUNCTION: 0x006182F0
void LodBand::RemoveObject(unsigned int id, unsigned char notify)
{
    double t = f10;
    f10 = (float)(t - (double)reinterpret_cast<std::map<unsigned int, LodEntry>*>(&tree)->at(&id)->cost);
    tree.erase(&id);
    if (notify != 0) {
        CObj* obj = g_clientExoApp->GetObjectById(id);
        if (obj != 0) {
            Target* t2 = obj->part.vf60();
            if (t2 != 0) {
                t2->vf48(unk18);
            }
        }
    }
}

// From src/Rendering/0x00618370_LodBand_EvictOverBudget.cpp
// FUNCTION: 0x00618370
void LodBand::EvictOverBudget()
{
    LodBand* self = this;
    float diff = self->f8 - self->fC;
    double d = diff;
    while (self->f10 > d) {
        if (!(self->f10 > 0.0f)) return;
        LodEntry best;
        best.weight = -1.0f;
        struct { LodMap::const_iterator iter; bool valid; } it;
        const LodMap* map = reinterpret_cast<const LodMap*>(&self->tree);
        if (map->size() != 0) {
            bool valid = true;
            it.iter = map->begin();
            it.valid = valid;
            do {
                bool c = it.valid;
                const LodEntry* entry;
                if (c) entry = &it.iter->second;
                else entry = reinterpret_cast<const LodEntry*>(self->unk2C);
                LodEntry cur = *entry;
                if (cur.weight > best.weight) best = *entry;
                if (!c) goto done;
                ++it.iter;
                if (it.iter == map->end()) goto exhausted;
            } while (it.valid);
            goto done;
        }
    exhausted:
        it.valid = false;
    done:
        if (best.IsIdSet()) self->RemoveObject(best.id, 1);
    }
}

// From src/Rendering/0x006188F0_LodBand_LodBand.cpp
// FUNCTION: 0x006188F0
LodBand::LodBand()
{
    f0 = 0.0f;
    f4 = 0.0f;
    unk14 = 0;
    f8 = 0.0f;
    unk18 = -1;
    fC = 0.0f;
    LodKey buf;
    const LodKey* p = reinterpret_cast<Stub*>(&buf)->Reset_Id_0x00_Floats_0x08_0x0C();
    LodKey k = *p;
    reinterpret_cast<std::_Tree<LodMapTraits>*>(&tree)->std::_Tree<LodMapTraits>::_Tree(k);
}

// From src/Rendering/0x00618950_LodBand_Add.cpp
// FUNCTION: 0x00618950
void LodBand::Add(const void* entry)
{
    const LodEntry* e = (const LodEntry*)entry;
    unsigned int out[3];
    LodKey key;
    struct P { unsigned first; LodEntry second; } p = { e->id, *e };
    LodKey& k2 = *(LodKey*)&p;
    (void)key;
    tree.FUN_006180F0(out, &k2);
    f10 = e->cost + f10;
    EvictOverBudget();
}

// From src/Rendering/0x006189C0_LodBand_LodBand.cpp
// FUNCTION: 0x006189C0
LodBand::~LodBand()
{
    int buf[2];
    std::_Tree<LodMapTraits>* t = &tree;
    std::_Tree<LodMapTraits>::iterator f = { t, *t->head };
    std::_Tree<LodMapTraits>::iterator l = { t, t->head };
    t->FUN_006181B0(buf, f, l);
    ECMemory::operator_delete(t->head);
    t->head = 0;
    t->unk8 = 0;
}
