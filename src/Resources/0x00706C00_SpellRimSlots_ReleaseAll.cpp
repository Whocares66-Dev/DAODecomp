#include "SpellRimSlots.h"
#include "Animation/KeyedEntryList.h"
#include "ECBase/ECDynArray.h"
#include "ECResMan/ResMan.h"
#include "WStringMap.h"

class AnimModel
{
  public:
    virtual ~AnimModel();
};

extern WStringMap<int> g_rimRefCounts;

static __forceinline const ECBase::ECString &RimKey(const WStringMap<int> &m, const WStringMap<int>::Iterator &i)
{
    return i.valid ? i.it->first : m.name;
}

namespace SpellRimSlots
{

// FUNCTION: 0x00706C00
void __cdecl ReleaseAll()
{
    volatile unsigned int first;
    volatile unsigned int last;
    KeyedEntryList::s_entries.GetFirstAndLast((void *)&first, (void *)&last);
    unsigned int p = first;
    unsigned int end = last;
    if (p < end)
    {
        do
        {
            KeyedEntryList::Entry *e = (KeyedEntryList::Entry *)p;
            if (e->obj != 0)
            {
                delete e->obj;
            }
            p += sizeof(KeyedEntryList::Entry);
        } while (p < end);
    }
    reinterpret_cast<ECBase::ECDynArray<KeyedEntryList::Entry> *>(&KeyedEntryList::s_entries)->Clear(false);

    WStringMap<int>::Iterator it;
    g_rimRefCounts.Begin(it);
    while (it.valid)
    {
        if (g_rimRefCounts.Value(it) > 0)
        {
            ECResMan::Manager()->ReleaseRim(const_cast<ECBase::ECString *>(&RimKey(g_rimRefCounts, it)));
        }
        g_rimRefCounts.Next(it);
    }
    g_rimRefCounts.map.clear();
}

} // namespace SpellRimSlots
