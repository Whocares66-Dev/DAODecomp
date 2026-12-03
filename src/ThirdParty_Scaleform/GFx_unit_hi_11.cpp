#include "gfx/GArray.h"
#include "gfx/Text/GFxStyleSheet.h"
#include <string.h>

struct GFxSGMLTokenW
{
    int Type;
    const wchar_t *pText;
    unsigned Length;
};

struct GFxSGMLTokenArrayW
{
    GFxSGMLTokenW *pData;
    unsigned Size;
};

int __cdecl FUN_00985880(const wchar_t *, const char *, int);

// Applies normal or bold styling to each object based on the supplied entry.
// From src/ThirdParty_Scaleform/0x009AA4E0_FUN_009AA4E0.cpp
// FUNCTION: 0x009AA4E0
void __stdcall FUN_009AA4E0(GTL::garray<GFxTextFormat *> *objects, GFxSGMLTokenArrayW *entries)
{
    unsigned index = 0;
    if (entries->pData[0].Type == 2)
    {
        index = 1;
        if (entries->Size < 2)
            return;
    }
    GFxSGMLTokenW *entry = &entries->pData[index];
    int type = entry->Type;
    if (type != 0 && (type != 1 || entry->Length <= 2))
        return;
    unsigned length = entry->Length;
    const wchar_t *text = entry->pText;
    if (type == 1)
    {
        text += 1;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985880(text, "normal", n) == 0)
    {
        for (unsigned i = 0; i < objects->size(); ++i)
            (*objects)[i]->SetBold(false);
    }
    else
    {
        if (length >= 4)
            length = 4;
        if (FUN_00985880(text, "bold", length) == 0)
        {
            for (unsigned i = 0; i < objects->size(); ++i)
                (*objects)[i]->SetBold(true);
        }
    }
}

// The string-key lookup uses the x86 member calling convention.
__declspec(nothrow) const GFxTextStyle *__fastcall FUN_009ABC60(const GFxTextStyleManager *, void *,
                                                                GFxTextStyleKey::KeyType, const GFxString &);

// From src/ThirdParty_Scaleform/0x009ABCF0_FUN_009ABCF0.cpp
// FUNCTION: 0x009ABCF0
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len) const
{
    if (len == UPInt(-1))
        len = strlen(name);
    GFxString key(name, len);
    typedef const GFxTextStyle *(__thiscall * Lookup)(const GFxTextStyleManager *, GFxTextStyleKey::KeyType,
                                                      const GFxString &);
    return reinterpret_cast<Lookup>(FUN_009ABC60)(this, type, key);
}
