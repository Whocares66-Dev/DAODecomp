#include "../../include/LodBand.h"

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

// From src/Rendering/0x006182F0_LodBand_RemoveObject.cpp
// FUNCTION: 0x006182F0
void LodBand::RemoveObject(unsigned int id, unsigned char notify)
{
    double t = f10;
    f10 = (float)(t - (double)entries.FindValue(id).cost);
    entries.entries.erase(id);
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
        struct { LodMap::const_iterator it; bool valid; } it;
        const LodMap* map = &self->entries.entries;
        if (map->size() != 0) {
            bool valid = true;
            it.it = map->begin();
            it.valid = valid;
            do {
                bool c = it.valid;
                const LodEntry* entry;
                if (c) entry = &it.it->second;
                else entry = &self->entries.defaultValue;
                LodEntry cur = *entry;
                if (cur.weight > best.weight) best = *entry;
                if (!c) goto done;
                ++it.it;
                if (it.it == map->end()) goto exhausted;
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
    : f0(0.0f), f4(0.0f), f8(0.0f), fC(0.0f), unk14(0), unk18(-1), entries(LodEntry())
{
}

// From src/Rendering/0x00618950_LodBand_Add.cpp
// FUNCTION: 0x00618950
void LodBand::Add(const void* entry)
{
    const LodEntry* e = (const LodEntry*)entry;
    entries.entries.insert(LodMap::value_type(e->id, *e));
    f10 = e->cost + f10;
    EvictOverBudget();
}

// From src/Rendering/0x006189C0_LodBand_LodBand.cpp
// FUNCTION: 0x006189C0
LodBand::~LodBand()
{
}
