#include "OfferManager.h"
#include "CClientOptions.h"
#include "CTlkTable.h"
#include "ECFileAccess/Aliases.h"

extern CClientOptions* g_ClientOptions;
extern CTlkTable* g_tlkTable;

template<> void* ECBase::ECDynArray<AddInItem>::At(unsigned int n);

static __forceinline AddInItem& AtIndex(ECBase::ECDynArray<AddInItem>& arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<AddInItem>::s_default;
}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

static __forceinline void ReplaceAllStrings(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
}

// FUNCTION: 0x004A2BA0
void OfferManager::ReleaseAllOfferSources()
{
    ECBase::ECString locale;
    ECBase::ECString quality("high");
    if (g_ClientOptions != 0) {
        locale = *g_ClientOptions->attr118.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2) {
            quality = "medium";
        }
    }
    int n = addIns0.size();
    if (n - 1 >= 0) {
        int i = n - 1;
        do {
        ReleaseOfferSource(AtIndex(addIns0, i).w38);
        ECBase::ECString name = AtIndex(addIns0, i).w38.ToLowerAscii();
        ReplaceAllStrings(name, " ", "");
        ECBase::ECString tlk = name + L"_c";
        if (AtIndex(addIns0, i).unk138 == 2 || AtIndex(addIns0, i).unk138 == 1) {
            if (AtIndex(addIns0, i).unk1a5) {
                g_tlkTable->UnloadFile(tlk);
                ECBase::ECString path = AtIndex(addIns0, i).w38 + L"\\" + "core";
                ReleaseOfferSource(path + FindAlias("CAMP_OVERRIDE"));
                ReleaseOfferSource(path + FindAlias("CAMP_PATCH"));
                ReleaseOfferSource(path + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_VO"));
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseOfferSource(path + FindAlias("CAMP_ENV"));
                ReleaseOfferSource(path + FindAlias("CAMP_DATA"));
                ReleaseOfferSource(path + L"\\");
            }
            if (AtIndex(addIns0, i).unk1a6) {
                g_tlkTable->UnloadFile(name);
                ECBase::ECString path = AtIndex(addIns0, i).w38 + L"\\" + "module";
                ReleaseOfferSource(path + FindAlias("CAMP_OVERRIDE"));
                ReleaseOfferSource(path + FindAlias("CAMP_PATCH"));
                ReleaseOfferSource(path + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_VO"));
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseOfferSource(path + FindAlias("CAMP_ENV"));
                ReleaseOfferSource(path + FindAlias("CAMP_DATA"));
                ReleaseOfferSource(path + L"\\");
            }
            if (AtIndex(addIns0, i).unk1a7) {
                ReleaseOfferSource(AtIndex(addIns0, i).w38 + L"\\");
            }
        } else if (AtIndex(addIns0, i).unk138 == 0) {
            if (AtIndex(addIns0, i).unk1a5) {
                g_tlkTable->UnloadFile(tlk);
                ReleaseOfferSource(((AddInItem*)addIns0.At(i))->w38);
            }
        }
        ECBase::ECString base(L"core");
        base = base + "\\" + L"textures" + "\\";
        ReleaseOfferSource(AtIndex(addIns0, i).w38 + "\\" + base + L"patch_" + quality);
        ReleaseOfferSource(AtIndex(addIns0, i).w38 + "\\" + base + quality);
        AtIndex(addIns0, i).unk1ac = 0;
    } while (--i >= 0);
    }
    ClearAddInItems();
    reinterpret_cast<ECBase::ECDynArray<AddInItem>*>(&addIns2)->Clear(false);
    reinterpret_cast<ECBase::ECDynArray<AddInItem>*>(&addIns)->Clear(false);
    unk98 = 1;
}
