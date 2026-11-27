#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECResMan/ResMan.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "GdaStore.h"
#include "CRules.h"
#include "CSAreaList.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "TexManager/TextureManager.h"
#include "Stub.h"

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);

extern CRules* g_rules;

namespace ECResMan {
unsigned char __stdcall ReloadModelInstances(void* resource);
void __cdecl ReloadChangedResources(bool flag);
}

// This call site passes the module in ECX. The shared implementation uses only the stack argument.
typedef unsigned char (__thiscall *ReloadModelFn)(CCModule*, void*);

// FUNCTION: 0x006031C0
void __cdecl ECResMan::ReloadChangedResources(bool flag)
{
    ECBase::ECDynArray<ECBase::ECString> names(0);
    names.push_back(L"PATCH:");
    names.push_back(L"ADDINS:");
    names.push_back(L"BUILD_ADDINS:");
    reinterpret_cast<AddInsManager*>(EclipseGame::Get())->LoadAddInsXml(flag);
    if (flag && EclipseGame::Get()) {
        OnlineFeatures* online = EclipseGame::Get()->GetOnlineFeatures();
        reinterpret_cast<Stub*>(online)->NoOp();
    }
    ECBase::ECDynArray<ECBase::ECString>* changed =
        static_cast<ECBase::ECDynArray<ECBase::ECString>*>(Manager()->RescanDirectorySources(&names));
    if (changed) {
        bool reloadTextures = false;
        ECBase::ECString name;
        ECBase::ECString ext;
        const unsigned int count = changed->InlineSize();
        for (unsigned int i = 0; i < count; ++i) {
            name = (*changed)[i];
            unsigned int pos = name.find(L'.', 0);
            if (pos != ECBase::ECString::npos) {
                ext = name.CheckedSubstring(pos + 1, 3);
                if (ext == L"msh" || ext == L"mmh" || ext == L"phy" || ext == "skl") {
                    name = name.Left(pos);
                    if (g_clientExoApp && g_clientExoApp->GetModule()) {
                        ReloadModelFn reload = reinterpret_cast<ReloadModelFn>(&ECResMan::ReloadModelInstances);
                        reload(g_clientExoApp->GetModule(), &name);
                    }
                } else if (ext == L"dds" || ext == L"xds" || ext == L"tga") {
                    reloadTextures = true;
                } else {
                    (void)(ext == L"gda");
                }
            }
        }
        delete changed;
        if (reloadTextures == true) {
            TexManager::TextureManager* tm = TexManager::TextureManager::Get();
            tm->ReloadTextures(false);
        }
        if (g_rules) {
            g_rules->gdaStore->LoadEnvironmentTables();
            g_rules->gdaStore->Load();
        }
        if (EclipseGame::Get() && EclipseGame::Get()->GetOnlineFeatures()->offerMgr) {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->ReloadOffers();
        }
        if (g_clientExoApp && g_clientExoApp->GetModule()) {
            if (CSAreaList* area = g_clientExoApp->GetModule()->areaList) {
                area->CollectPRCScripts();
                area->RunPRCScripts();
            }
        }
    }
}
