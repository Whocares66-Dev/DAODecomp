#include "AddInsManager.h"
#include "CClientOptions.h"
#include "CTlkTable.h"
#include "ECFileAccess/Aliases.h"
#include <windows.h>

extern CClientOptions* g_ClientOptions;
extern CTlkTable* g_tlkTable;

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// FUNCTION: 0x005F9070
void AddInsManager::ReleaseAllResources()
{
    ECBase::ECString locale;
    ECBase::ECString texQuality("high");

    if (g_ClientOptions != 0) {
        locale = *g_ClientOptions->attr118.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2) {
            texQuality = "medium";
        }
    }

    for (int i = (int)InlineSize() - 1; i >= 0; --i) {
        ReleaseFolderSource((*this)[i].w1c);
        if ((*this)[i].field15d && ((*this)[i].pad150 == 2 || (*this)[i].pad150 == 1)) {
            ECBase::ECString tlkName = (*this)[i].w1c.ToLowerAscii();
            ReplaceAllStr(tlkName, " ", "");
            g_tlkTable->UnloadFile(tlkName);

            if ((*this)[i].b175) {
                ECBase::ECString coreTlk = (*this)[i].w1c + L"_c";
                g_tlkTable->UnloadFile(coreTlk);

                ECBase::ECString corePath = (*this)[i].w1c + L"\\" + "core";
                ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                (*this)[i].b175 = 0;
            }

            if ((*this)[i].b176) {
                ECBase::ECString modPath = (*this)[i].w1c + L"\\" + "module";
                ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                ReleaseFolderSource(modPath + L"\\");
                (*this)[i].b176 = 0;
            }
        }

        ECBase::ECString texPath(L"core");
        texPath = texPath + "\\" + L"textures" + "\\";
        ReleaseFolderSource((*this)[i].w1c + "\\" + texPath + L"patch_" + texQuality);
        ReleaseFolderSource((*this)[i].w1c + "\\" + texPath + texQuality);
    }

    entries20.Clear(false);
    CloseHandle(unk2F8);
}
