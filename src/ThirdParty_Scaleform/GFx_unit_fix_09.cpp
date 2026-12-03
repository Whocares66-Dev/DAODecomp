// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

void *__fastcall FUN_009A90C0(GFxTextStyleKey *, void *, GFxTextStyleKey::KeyType, GFxString);

template <>
template <>
SPInt GFxTextStyleManager::StyleHash::container::find_index_core(const GFxTextStyleKey &key, UPInt hashValue) const;
template <> template <> void GFxTextStyleManager::StyleHash::container::remove_alt(const GFxTextStyleKey &key);

// FUNCTION: 0x009ABDD0
void GFxTextStyleManager::ClearStyle(GFxTextStyleKey::KeyType type, const GFxString &name)
{
    struct KeyBuf
    {
        GFxTextStyleKey::KeyType Type;
        SInt32 *volatile pData;
        UPInt HashValue;
    } keyBuf;
    GFxTextStyleKey &key = *reinterpret_cast<GFxTextStyleKey *>(&keyBuf);
    ((void(__thiscall *)(GFxTextStyleKey *, GFxTextStyleKey::KeyType, GFxString))FUN_009A90C0)(&key, type, name);
    GFxTextStyle **ppstyle = Styles.get(key);
    if (ppstyle)
    {
        delete *ppstyle;
        Styles.remove(key);
    }
    SInt32 *q = keyBuf.pData;
    if (GAtomicOps<SInt32>::ExchangeAdd_NoSync(q + 2, -1) - 1 == 0)
        GMemory::Free(q);
}
