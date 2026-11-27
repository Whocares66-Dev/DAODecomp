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
#include "Resources.h"
#include "LoadModuleResourcesTask.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Mutex.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"

extern ECBase::ECString g_emptyString;

extern CRules* g_rules;

extern CClientOptions* g_ClientOptions;

extern GUI::ScaleformManager* g_scaleformManager;

extern CTlkTable* g_tlkTable;

extern const unsigned int DAT_00AF046C;

EclipseGame* FUN_00401F30();

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

static __forceinline unsigned ListCount(Gff4::ListReader& l)
{
    if (l.base != 0 && l.fieldBase != -1) {
        return *(unsigned*)((char*)l.base + l.fieldBase);
    }
    return 0;
}

// FUNCTION: 0x005FCE80
void ModuleResourceManager::LoadModuleResources(ECBase::ECString moduleName, bool async, bool loadRules, bool loadAtlas)
{
    if (async) {
        LoadModuleResourcesTask* task = new LoadModuleResourcesTask(moduleName);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        return;
    }

    static Multithreading::Mutex s_mutex(true, 0);
    if (!s_mutex.Lock(-1)) {
        return;
    }

    if (resourcesLoaded == true) {
        if (moduleName.EqualsNoCase(&loadedModuleName)) {
            goto after;
        }
        UnloadModuleResources();
    }
    {
        loadedModuleName = moduleName;
        g_ClientOptions->attr168.Set(moduleName);
        g_ClientOptions->SaveToDragonAgeIni();
        g_ClientOptions->CopyToSaved(true);

        ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());

        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_SOUND", 0), true, 0xC357, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_VO", 0), true, 0xC356, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 0), true, 0xC355, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 0), true, 0xC354, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 0) + locale + L"\\"), true, 0xC353, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 0), true, 0xC352, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 0), true, 0xC350, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 0), false, 0xC358, 0, 0, 0, 0);

        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 1), true, 0x4E24, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 1), true, 0x4E23, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 1) + locale + L"\\"), true, 0x4E22, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 1), true, 0x4E21, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 1), true, 0x4E20, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 1), true, 0x4E23, 0, 0, 0, 0);

        ECBase::ECString path(moduleName);
        path.RemoveInvalidCharacters(true, false, false);
        path.append(L".cif");
        Resources res = Resources::FindNoWait(&path, DAT_00AF046C);
        if (g_rules != 0) {
            GdaStore* store = g_rules->gdaStore;
            if (store != 0) {
                store->DeleteIndexedTables();
            }
        }
        if (res.resource != 0) {
            while (res.State() == 1) {
            }
            if (res.State() == 2) {
                unsigned size = res.Size();
                Gff4::ImageView view(res.Data(), size);
                if ((unsigned char)((Gff4::StructReader*)&view)->HasGff4Header()) {
                    unsigned int listStorage[2];
                    Gff4::ListReader& list = *reinterpret_cast<Gff4::ListReader*>(listStorage);
                    view.GetRootStructReader().GetListReaderById(&list, 0x42E4);
                    if ((unsigned char)list.IsValid()) {
                        int quality = 2;
                        if (g_ClientOptions != 0) {
                            quality = g_ClientOptions->texturePack.Get();
                        }
                        ECBase::ECString texturesFolder;
                        ECBase::ECString patchTexturesFolder;
                        BuildTextureFolders(quality, texturesFolder, patchTexturesFolder);
                        unsigned int listBase = listStorage[0];
                        int fb = (int)listStorage[1];
                        for (unsigned i = 0; i < ListCount(list); i++) {
                            ECBase::ECString pkg((const wchar_t*)Gff4::ReadStringPtrAt(list.base, fb + 4 + i * 4));
                            packageNames.push_back(pkg);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_DATA"), true, 70006 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_LOCALE") + locale + L"\\"), true, 70003 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_ENV"), false, 70004 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(pkg, g_emptyString) + texturesFolder), true, 70005 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_AUDIO_VO"), true, 70007 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_AUDIO_SOUND"), true, 70008 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_OVERRIDE"), true, 70000 + i * 100, 0, 0, 1, 0);
                            ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(pkg, g_emptyString) + patchTexturesFolder), true, 70001 + i * 100, 0, 0, 1, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_PATCH"), true, 70002 + i * 100, 0, 0, 1, 0);
                            if (g_tlkTable != 0) {
                                ECBase::ECString tlkName(pkg);
                                ReplaceAllStr(tlkName, L" ", L"");
                                g_tlkTable->LoadTables(tlkName);
                            }
                        }
                    }
                }
            }
            res.Release();
        }

        AddInsManager* addInMgr = EclipseGame::Get()->GetAddInManager();
        addInMgr->MountResources(moduleName, true);
        if (EclipseGame::Get() != 0) {
            EclipseGame::Get();
            if (FUN_00401F30() != 0) {
                EclipseGame::Get();
                OnlineFeatures* online = FUN_00401F30()->GetOnlineFeatures();
                if (online->offerMgr != 0) {
                    online->offerMgr->SetAddInModuleSources(&moduleName, true);
                }
            }
        }
        if (g_rules != 0) {
            GdaStore* store = g_rules->gdaStore;
            if (store != 0) {
                store->Load();
            }
        }
        SoundManager::Get()->SyncProjects();
        resourcesLoaded = true;
        rulesLoaded = false;
    }
after:
    if (loadRules && !rulesLoaded && g_rules != 0) {
        g_rules->Load();
        rulesLoaded = true;
    }
    if (loadAtlas) {
        g_scaleformManager->LoadAtlasDescriptors();
        g_scaleformManager->LoadIconAtlases();
    }
    s_mutex.Unlock();
}
