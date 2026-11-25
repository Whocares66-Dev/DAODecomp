#include <algorithm>
#include <functional>
#include "Eclipse/IGraphicsInternal.h"
#include "CClientOptions.h"
#include "SmartData/Attribute.h"
// Candidate for 0x005E3980 CClientOptions::BuildRefreshRateChoices.

struct Ent12 {
    unsigned a;
    unsigned b;
    unsigned c;
};

// out of line in the exe: std::vector<?>::size 0x005DD7B0 (12-byte elements)
template<> std::vector<Ent12>::size_type std::vector<Ent12>::size() const;

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x005E3980
void CClientOptions::BuildRefreshRateChoices()
{
    int rate;
    SmartData::Attribute<int>* indexAttribute = &refreshRateIndex;
    CClientOptions* options = this;
    ((void (__thiscall*)(void*, int))(*(void***)indexAttribute)[21])(indexAttribute, 0);

    std::pair<int, int>* chosen;
    unsigned sel = (unsigned)screenResIndex.Get();
    chosen = &resolutions[sel];

    void* r = g_graphics->GetDisplayEnumerator();
    ECBase::ECDynArray<Ent12>* list = (ECBase::ECDynArray<Ent12>*)((void* (__thiscall*)(void*))(*(void***)r)[3])(r);

    ECBase::ECDynArray<int>* out = &refreshRates;
    out->VectorClear(0);

    unsigned i = 0;
    if (list->size() > 0) {
        do {
            Ent12* e;
            e = &(*list)[i];
            if (e->a == (unsigned)chosen->first) {
                Ent12* e2 = &(*list)[i];
                if (e2->b == (unsigned)chosen->second) {
                    Ent12* e3 = &(*list)[i];
                    rate = (int)e3->c;
                    int idx = out->IndexOf(rate);
                    if (idx == -1) {
                        out->push_back(rate);
                    }
                }
            }
            i = i + 1;
        } while (i < list->size());
    }

    std::sort(out->begin(), out->end(), std::less<int>());

    for (unsigned j = 0; j < options->refreshRates.InlineSize(); ++j) {
        int* p = &(*out)[j];
        if (*p == options->refreshRate.Get()) {
            ((void (__thiscall*)(void*, int))(*(void***)indexAttribute)[21])(indexAttribute, (int)j);
            break;
        }
    }
}
