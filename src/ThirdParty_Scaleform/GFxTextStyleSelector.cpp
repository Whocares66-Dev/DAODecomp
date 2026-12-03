// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <windows.h>
#include <new>
#include "gfx/Text/GFxStyleSheet.h"
#include "CSSHandler.h"

// The style table's view for the selector lookup: the manager's first member is its hash set.
struct SelectorRef
{
    unsigned *p;
    SelectorRef(const SelectorRef &r) : p(r.p)
    {
        InterlockedExchangeAdd((LONG *)(p + 2), 1);
    }
};
struct SelectorKey
{
    int type;
    SelectorRef data;
    unsigned hash;
    SelectorKey(int, SelectorRef);
};
struct SelectorEntry
{
    SelectorKey key;
    GFxTextStyle *value;
    int next;
};
struct SelectorTableData
{
    unsigned count, mask;
    int unk8;
    SelectorEntry entries[1];
};
struct SelectorPair
{
    SelectorKey *first;
    GFxTextStyle **second;
};
struct SelectorTable
{
    SelectorTableData *data;
    int FUN_009AA900(const SelectorKey &, unsigned);
    void FUN_009ABAC0(SelectorPair *, unsigned);
};

// Finds or creates the style a selector names (a leading '.' makes it a class selector) and appends it to
// the styles the current rule applies to.
// FUNCTION: 0x009AC070
template <> void TextStyleParserHandler<char>::OnSelector(Token *selector, Styles *styles)
{
    GFxString name;
    int type = 0;
    if (selector->Length > 0 && selector->pData[0] == '.')
    {
        type = 1;
        name.AppendString(selector->pData + 1, selector->Length - 1);
    }
    else
        name.AppendString(selector->pData, selector->Length);
    SelectorKey key(type, *reinterpret_cast<SelectorRef *>(&name));
    GFxTextStyle *style = 0;
    SelectorTable *table = reinterpret_cast<SelectorTable *>(pManager);
    if (table->data)
    {
        unsigned hash = table->data->mask & key.hash;
        int index = table->FUN_009AA900(key, hash);
        if (index >= 0)
        {
            SelectorEntry *entry = &table->data->entries[index];
            if (entry && &entry->value)
                style = entry->value;
        }
    }
    if (!style)
    {
        style = new GFxTextStyle;
        selector = reinterpret_cast<Token *>(style);
        SelectorPair pair = {&key, reinterpret_cast<GFxTextStyle **>(&selector)};
        reinterpret_cast<SelectorTable *>(pManager)->FUN_009ABAC0(&pair, key.hash);
    }
    else
        style->Reset();
    styles->push_back(style);
    unsigned *shared = key.data.p;
    if (InterlockedExchangeAdd((LONG *)(shared + 2), -1) - 1 == 0)
        GMemory::Free(shared);
}

// FUNCTION: 0x009AC1B0
template <> void TextStyleParserHandler<wchar_t>::OnSelector(Token *selector, Styles *styles)
{
    GFxString name;
    int type = 0;
    if (selector->Length > 0 && selector->pData[0] == L'.')
    {
        type = 1;
        name.AppendString(selector->pData + 1, selector->Length - 1);
    }
    else
        name.AppendString(selector->pData, selector->Length);
    SelectorKey key(type, *reinterpret_cast<SelectorRef *>(&name));
    GFxTextStyle *style = 0;
    SelectorTable *table = reinterpret_cast<SelectorTable *>(pManager);
    if (table->data)
    {
        unsigned hash = table->data->mask & key.hash;
        int index = table->FUN_009AA900(key, hash);
        if (index >= 0)
        {
            SelectorEntry *entry = &table->data->entries[index];
            if (entry && &entry->value)
                style = entry->value;
        }
    }
    if (!style)
    {
        style = new GFxTextStyle;
        selector = reinterpret_cast<Token *>(style);
        SelectorPair pair = {&key, reinterpret_cast<GFxTextStyle **>(&selector)};
        reinterpret_cast<SelectorTable *>(pManager)->FUN_009ABAC0(&pair, key.hash);
    }
    else
        style->Reset();
    styles->push_back(style);
    unsigned *shared = key.data.p;
    if (InterlockedExchangeAdd((LONG *)(shared + 2), -1) - 1 == 0)
        GMemory::Free(shared);
}
