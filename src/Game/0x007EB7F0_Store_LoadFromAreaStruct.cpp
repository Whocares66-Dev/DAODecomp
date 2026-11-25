#include "CResRef.h"
#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "Store.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

__forceinline const wchar_t* StoreTagChars(const ECBase::ECString& text) {
    return text.c_str();
}
#pragma inline_depth(0)









extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

class FlagGuard {
public:
    unsigned int old;
    __forceinline FlagGuard() : old(g_inventoryFlags) { g_inventoryFlags |= 2; }
    __forceinline ~FlagGuard() { g_inventoryFlags = old; }
};


// FUNCTION: 0x007EB7F0
unsigned int Store::LoadFromAreaStruct(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef)
{
    int result = 0;

    vf68();
    if (blockRef->block != 0) {
        FlagGuard guard;
        unsigned int defaultValue = 0;
        CResRef templateRef(blockRef->GetStringById(3, &defaultValue));
        result = LoadTemplate(&templateRef, true, 0);
        if (result != 0) {
            result = LoadFromStruct(blockRef);
        }
    } else {
        CResRef defaultRef;
        defaultRef.FromCString("");
        CResRef templateRef = gff->ReadFieldCResRef(structHandle, "TemplateResRef", &result, defaultRef);
        if (result != 0) {
            result = LoadTemplate(&templateRef, false, 0);
            if (result != 0) {
                result = ReadFields(gff, structHandle, 2);
            }
        }
    }

    // Inline the string access here; keep the earlier std::wstring destructor out of line.
#pragma inline_depth(255)
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, id);
    vf70(StoreTagChars(tagText));
    vf64();
    return result;
}
