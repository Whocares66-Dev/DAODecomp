#include "std/_Tree/const_iterator.h"

struct LodEntry {
    unsigned id, count;
    float weight, cost;
    __declspec(noinline) LodEntry();
    __declspec(noinline) bool IsIdSet() const;
};

LodEntry::LodEntry() : id(~0u), count(0), weight(0.0f), cost(0.0f) {}

bool LodEntry::IsIdSet() const
{
    return id != ~0u;
}

typedef std::map<unsigned, LodEntry> LodMap;

class LodBand {
public:
    float f0, f4, f8, fC, f10;
    int unk14, unk18;
    LodMap entries;
    unsigned unk28;
    LodEntry unk2C;
    void RemoveObject(unsigned int id, unsigned char notify);
    void EvictOverBudget();
};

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
        const LodMap* map = &self->entries;
        if (map->size() != 0) {
            bool valid = true;
            it.iter = map->begin();
            it.valid = valid;
            do {
                bool c = it.valid;
                const LodEntry* entry;
                if (c) entry = &it.iter->second;
                else entry = &self->unk2C;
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
