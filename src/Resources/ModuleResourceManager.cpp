#include "ModuleResourceManager.h"
#include "RIMTreeManager.h"
#include "CClientExoApp.h"
#include "ECResMan/ResMan.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "CTlkTable.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "SoundManager.h"
#include "GUI/ScaleformManager.h"

class RIMTree;

extern ECBase::ECString g_emptyString;

extern CRules* g_rules;

extern CClientOptions* g_ClientOptions;

extern GUI::ScaleformManager* g_scaleformManager;

extern CTlkTable* g_tlkTable;

EclipseGame* FUN_00401F30();

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}

// FUNCTION: 0x005FB800
void ModuleResourceManager::BuildTextureFolders(int quality, ECBase::ECString& texturesFolder, ECBase::ECString& patchTexturesFolder)
{
    ECBase::ECString qualityName;
    switch (quality) {
    case 2:
        qualityName.Assign(L"high");
        break;
    default:
        qualityName.Assign(L"medium");
        break;
    }
    {
        texturesFolder = ECBase::ECString(L"textures") + "\\" + qualityName + L"\\";
    }
    {
        patchTexturesFolder = ECBase::ECString(L"textures") + "\\" + L"patch_" + qualityName + L"\\";
    }
}

// FUNCTION: 0x005FBAB0
bool ModuleResourceManager::SetCurrentTree(void* name)
{
    RIMTree* node = FindNode(name);
    if (node != 0) {
        if (!node->AreAllRimsLoaded()) {
            RIMTree* cur = currentTree;
            RIMTree* p = node->parent;
            if (cur != 0 && cur != p) {
                Unload(cur);
            }
            RequestLoad(p);
            currentTree = p;
            Update(0.0f);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005FBBD0
bool ModuleResourceManager::GetAreaListName(void* outName)
{
    RIMTree* tree = currentTree;
    if (tree != 0) {
        *static_cast<ECBase::ECString*>(outName) = tree->name;
        return true;
    }
    return false;
}

// FUNCTION: 0x005FBC10
bool ModuleResourceManager::IsPackageLoaded(void* name)
{
    ECBase::ECString lower = ((ECBase::ECString*)name)->ToLowerAscii();
    for (unsigned idx=0; idx<packageNames.size(); ++idx) {
        if (lower == ((ECBase::ECString*)&packageNames[idx])->ToLowerAscii()) return true;
    }
    return false;
}

// FUNCTION: 0x005FBD50
void ModuleResourceManager::SwitchTextureQuality(int oldQuality, int newQuality)
{
    ECBase::ECString texturesFolder;
    ECBase::ECString patchTexturesFolder;
    BuildTextureFolders(oldQuality, texturesFolder, patchTexturesFolder);

    for (unsigned int i = 0; i < packageNames.size(); i++) {
        const ECBase::ECString* pkg = packageNames.GetOrDefault(i);
        ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + texturesFolder));
        ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + patchTexturesFolder));
    }

    ECBase::ECString newTexturesFolder;
    ECBase::ECString newPatchTexturesFolder;
    BuildTextureFolders(newQuality, newTexturesFolder, newPatchTexturesFolder);

    for (unsigned int i = 0; i < packageNames.size(); i++) {
        const ECBase::ECString* pkg = packageNames.GetOrDefault(i);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + newPatchTexturesFolder), true, 70001 + i * 100, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + newTexturesFolder), true, 70005 + i * 100, 0, 0, 0, 0);
    }
}

// FUNCTION: 0x005FC140
void ModuleResourceManager::UnloadModuleResources()
{
    if (!resourcesLoaded) {
        return;
    }

    if (g_rules != 0) {
        g_rules->PurgeUnused();
    }
    currentTree = 0;
    RIMTreeManager::Clear();

    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    if (g_rules != 0) {
        GdaStore* store = g_rules->gdaStore;
        if (store != 0) {
            store->DeleteIndexedTables();
        }
    }

    AddInsManager* addInMgr = EclipseGame::Get()->GetAddInManager();
    OfferManager* offerMgr = 0;
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get();
        if (FUN_00401F30() != 0) {
            EclipseGame::Get();
            offerMgr = FUN_00401F30()->GetOnlineFeatures()->offerMgr;
        }
    }
    addInMgr->MountResources(loadedModuleName, false);
    if (offerMgr != 0) {
        offerMgr->SetAddInModuleSources(&loadedModuleName, false);
    }

    int texQuality = 2;
    if (g_ClientOptions != 0) {
        texQuality = g_ClientOptions->texturePack.Get();
    }
    ECBase::ECString texturesFolder;
    ECBase::ECString patchTexturesFolder;
    BuildTextureFolders(texQuality, texturesFolder, patchTexturesFolder);
    g_scaleformManager->ClearTextureList1F4();

    for (unsigned int i = 0; i < packageNames.size(); i++) {
        const ECBase::ECString* pkg = packageNames.GetOrDefault(i);
        if (g_tlkTable != 0) {
            ECBase::ECString tlkName(*pkg);
            ReplaceAllStr(tlkName, L" ", L"");
            g_tlkTable->UnloadFile(tlkName);
        }
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_PATCH"));
        ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + patchTexturesFolder));
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_OVERRIDE"));
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_AUDIO_SOUND"));
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_AUDIO_VO"));
        ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + texturesFolder));
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_ENV"));
        ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_LOCALE") + locale + L"\\"));
        ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_DATA"));
    }

    packageNames.Clear(false);
    if (g_rules != 0) {
        GdaStore* store = g_rules->gdaStore;
        if (store != 0) {
            store->Load();
        }
    }
    SoundManager::Get()->SyncProjects();

    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 1));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 1));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 1));
    ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 1) + locale + L"\\"));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 1));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 1));

    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 0));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 0));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 0));
    ECResMan::Manager()->ReleaseSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 0) + locale + L"\\"));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 0));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 0));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_VO", 0));
    ECResMan::Manager()->ReleaseSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_SOUND", 0));

    if (g_rules != 0) {
        g_rules->Load();
    }
    loadedModuleName = g_emptyString;
    resourcesLoaded = false;
    rulesLoaded = false;
}
