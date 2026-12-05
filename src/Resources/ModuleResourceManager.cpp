// The original translation unit of the object 0x005FB800..0x005FE060 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "MapWithDescriptor.h"
#include "LocString.h"
#include "ModuleResourceManager.h"
#include "Resources.h"
#include "LoadModuleResourcesTask.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Mutex.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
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

extern CRules *g_rules;

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

extern CTlkTable *g_tlkTable;

extern const unsigned int DAT_00AF046C;

static __forceinline unsigned ListCount(Gff4::ListReader &l)
{
    if (l.base != 0 && l.fieldBase != -1)
    {
        return *(unsigned *)((char *)l.base + l.fieldBase);
    }
    return 0;
}

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}

// FUNCTION: 0x005DB760 ModuleResourceManager::~ModuleResourceManager
void ModuleResourceManager_EmitDestructor(ModuleResourceManager *p)
{
    p->ModuleResourceManager::~ModuleResourceManager();
}

// FUNCTION: 0x005FB800
void ModuleResourceManager::BuildTextureFolders(int quality, ECBase::ECString &texturesFolder,
                                                ECBase::ECString &patchTexturesFolder)
{
    ECBase::ECString qualityName;
    switch (quality)
    {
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
bool ModuleResourceManager::SetCurrentTree(void *name)
{
    RIMTree *node = FindNode(name);
    if (node != 0)
    {
        if (!node->AreAllRimsLoaded())
        {
            RIMTree *cur = currentTree;
            RIMTree *p = node->parent;
            if (cur != 0 && cur != p)
            {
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

// From
// src/Resources/0x005FBB10_LoadModuleResourcesTask_LoadModuleResourcesTask.cpp
// FUNCTION: 0x005FBB10
LoadModuleResourcesTask::LoadModuleResourcesTask(const ECBase::ECString &name) : Multithreading::Task(5)
{
    moduleName = name;
}

// Suppress the destructor's vftable store, retaining constructor emission
// above.
class __declspec(novtable) LoadModuleResourcesTask;

// From
// src/Resources/0x005FBB80_LoadModuleResourcesTask_LoadModuleResourcesTask.cpp
// FUNCTION: 0x005FBB80
LoadModuleResourcesTask::~LoadModuleResourcesTask()
{
}

// FUNCTION: 0x005FBBD0
bool ModuleResourceManager::GetAreaListName(void *outName)
{
    RIMTree *tree = currentTree;
    if (tree != 0)
    {
        *static_cast<ECBase::ECString *>(outName) = tree->name;
        return true;
    }
    return false;
}

// FUNCTION: 0x005FBC10
bool ModuleResourceManager::IsPackageLoaded(void *name)
{
    ECBase::ECString lower = ((ECBase::ECString *)name)->ToLowerAscii();
    for (unsigned idx = 0; idx < packageNames.size(); ++idx)
    {
        if (lower == ((ECBase::ECString *)&packageNames[idx])->ToLowerAscii())
            return true;
    }
    return false;
}

// FUNCTION: 0x005FBD50
void ModuleResourceManager::SwitchTextureQuality(int oldQuality, int newQuality)
{
    ECBase::ECString texturesFolder;
    ECBase::ECString patchTexturesFolder;
    BuildTextureFolders(oldQuality, texturesFolder, patchTexturesFolder);

    for (unsigned int i = 0; i < packageNames.size(); i++)
    {
        const ECBase::ECString *pkg = packageNames.GetOrDefault(i);
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + texturesFolder);
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) +
                                           patchTexturesFolder);
    }

    ECBase::ECString newTexturesFolder;
    ECBase::ECString newPatchTexturesFolder;
    BuildTextureFolders(newQuality, newTexturesFolder, newPatchTexturesFolder);

    for (unsigned int i = 0; i < packageNames.size(); i++)
    {
        const ECBase::ECString *pkg = packageNames.GetOrDefault(i);
        ECResMan::Manager()->AddSource(
            &(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + newPatchTexturesFolder), true, 70001 + i * 100,
            0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + newTexturesFolder),
                                       true, 70005 + i * 100, 0, 0, 0, 0);
    }
}

// FUNCTION: 0x005FC140
void ModuleResourceManager::UnloadModuleResources()
{
    if (!resourcesLoaded)
    {
        return;
    }

    if (g_rules != 0)
    {
        g_rules->PurgeUnused();
    }
    currentTree = 0;
    RIMTreeManager::Clear();

    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    if (g_rules != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        if (store != 0)
        {
            store->DeleteIndexedTables();
        }
    }

    AddInsManager *addInMgr = EclipseGame::Get()->GetAddInManager();
    OfferManager *offerMgr = 0;
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get();
        if (EclipseGame::Get() != 0)
        {
            EclipseGame::Get();
            offerMgr = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        }
    }
    addInMgr->MountResources(loadedModuleName, false);
    if (offerMgr != 0)
    {
        offerMgr->SetAddInModuleSources(&loadedModuleName, false);
    }

    int texQuality = 2;
    if (g_ClientOptions != 0)
    {
        texQuality = g_ClientOptions->texturePack.Get();
    }
    ECBase::ECString texturesFolder;
    ECBase::ECString patchTexturesFolder;
    BuildTextureFolders(texQuality, texturesFolder, patchTexturesFolder);
    g_scaleformManager->ClearTextureList1F4();

    for (unsigned int i = 0; i < packageNames.size(); i++)
    {
        const ECBase::ECString *pkg = packageNames.GetOrDefault(i);
        if (g_tlkTable != 0)
        {
            ECBase::ECString tlkName(*pkg);
            ReplaceAllStr(tlkName, L" ", L"");
            g_tlkTable->UnloadFile(tlkName);
        }
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_PATCH"));
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) +
                                           patchTexturesFolder);
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_OVERRIDE"));
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_AUDIO_SOUND"));
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_AUDIO_VO"));
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, g_emptyString) + texturesFolder);
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_ENV"));
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_LOCALE") + locale + L"\\");
        ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildPackageFolder(*pkg, L"CAMP_DATA"));
    }

    packageNames.Clear(false);
    if (g_rules != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        if (store != 0)
        {
            store->Load();
        }
    }
    SoundManager::Get()->SyncProjects();

    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(g_emptyString, 1));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 1));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 1));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 1) + locale + L"\\");
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 1));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 1));

    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(g_emptyString, 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 0) + locale + L"\\");
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_VO", 0));
    ECResMan::Manager()->ReleaseSource(g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_SOUND", 0));

    if (g_rules != 0)
    {
        g_rules->Load();
    }
    loadedModuleName = g_emptyString;
    resourcesLoaded = false;
    rulesLoaded = false;
}

// FUNCTION: 0x005FCE80
void ModuleResourceManager::LoadModuleResources(ECBase::ECString moduleName, bool async, bool loadRules, bool loadAtlas)
{
    if (async)
    {
        LoadModuleResourcesTask *task = new LoadModuleResourcesTask(moduleName);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        return;
    }

    static Multithreading::Mutex s_mutex(true, 0);
    if (!s_mutex.Lock(-1))
    {
        return;
    }

    if (resourcesLoaded == true)
    {
        if (moduleName.EqualsNoCase(loadedModuleName))
        {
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

        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_SOUND", 0), true, 0xC357, 0, 0,
                                       0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_AUDIO_VO", 0), true, 0xC356, 0, 0, 0,
                                       0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 0), true, 0xC355, 0, 0, 0,
                                       0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 0), true, 0xC354, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 0) + locale + L"\\"), true,
                                       0xC353, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 0), true, 0xC352, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 0), true, 0xC350, 0, 0, 1,
                                       0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 0), false, 0xC358, 0, 0, 0, 0);

        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_TOOLSET", 1), true, 0x4E24, 0, 0, 0,
                                       0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_DATA", 1), true, 0x4E23, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&(g_clientExoApp->BuildModuleFolder(L"CAMP_LOCALE", 1) + locale + L"\\"), true,
                                       0x4E22, 0, 0, 0, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_PATCH", 1), true, 0x4E21, 0, 0, 1, 0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(L"CAMP_OVERRIDE", 1), true, 0x4E20, 0, 0, 1,
                                       0);
        ECResMan::Manager()->AddSource(&g_clientExoApp->BuildModuleFolder(g_emptyString, 1), true, 0x4E23, 0, 0, 0, 0);

        ECBase::ECString path(moduleName);
        path.RemoveInvalidCharacters(true, false, false);
        path.append(L".cif");
        Resources res = Resources::FindNoWait(path, DAT_00AF046C);
        if (g_rules != 0)
        {
            GdaStore *store = g_rules->gdaStore;
            if (store != 0)
            {
                store->DeleteIndexedTables();
            }
        }
        if (res.resource != 0)
        {
            while (res.State() == 1)
            {
            }
            if (res.State() == 2)
            {
                unsigned size = res.Size();
                Gff4::ImageView view(res.Data(), size);
                if ((unsigned char)((Gff4::StructReader *)&view)->HasGff4Header())
                {
                    unsigned int listStorage[2];
                    Gff4::ListReader &list = *reinterpret_cast<Gff4::ListReader *>(listStorage);
                    {
                        Gff4::StructReader root;
                        static_cast<Gff4::StructReader *>(view.GetRootStructReader(&root))
                            ->GetListReaderById(&list, 0x42E4);
                    }
                    if ((unsigned char)list.IsValid())
                    {
                        int quality = 2;
                        if (g_ClientOptions != 0)
                        {
                            quality = g_ClientOptions->texturePack.Get();
                        }
                        ECBase::ECString texturesFolder;
                        ECBase::ECString patchTexturesFolder;
                        BuildTextureFolders(quality, texturesFolder, patchTexturesFolder);
                        unsigned int listBase = listStorage[0];
                        int fb = (int)listStorage[1];
                        for (unsigned i = 0; i < ListCount(list); i++)
                        {
                            ECBase::ECString pkg((const wchar_t *)Gff4::ReadStringPtrAt(list.base, fb + 4 + i * 4));
                            packageNames.push_back(pkg);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_DATA"), true,
                                                           70006 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(
                                &(g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_LOCALE") + locale + L"\\"), true,
                                70003 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_ENV"), false,
                                                           70004 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(
                                &(g_clientExoApp->BuildPackageFolder(pkg, g_emptyString) + texturesFolder), true,
                                70005 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_AUDIO_VO"),
                                                           true, 70007 + i * 100, 0, 0, 0, 0);
                            ECResMan::Manager()->AddSource(
                                &g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_AUDIO_SOUND"), true, 70008 + i * 100, 0,
                                0, 0, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_OVERRIDE"),
                                                           true, 70000 + i * 100, 0, 0, 1, 0);
                            ECResMan::Manager()->AddSource(
                                &(g_clientExoApp->BuildPackageFolder(pkg, g_emptyString) + patchTexturesFolder), true,
                                70001 + i * 100, 0, 0, 1, 0);
                            ECResMan::Manager()->AddSource(&g_clientExoApp->BuildPackageFolder(pkg, L"CAMP_PATCH"),
                                                           true, 70002 + i * 100, 0, 0, 1, 0);
                            if (g_tlkTable != 0)
                            {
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

        AddInsManager *addInMgr = EclipseGame::Get()->GetAddInManager();
        addInMgr->MountResources(moduleName, true);
        if (EclipseGame::Get() != 0)
        {
            EclipseGame::Get();
            if (EclipseGame::Get() != 0)
            {
                EclipseGame::Get();
                OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
                if (online->offerMgr != 0)
                {
                    online->offerMgr->SetAddInModuleSources(&moduleName, true);
                }
            }
        }
        if (g_rules != 0)
        {
            GdaStore *store = g_rules->gdaStore;
            if (store != 0)
            {
                store->Load();
            }
        }
        SoundManager::Get()->SyncProjects();
        resourcesLoaded = true;
        rulesLoaded = false;
    }
after:
    if (loadRules && !rulesLoaded && g_rules != 0)
    {
        g_rules->Reload();
        rulesLoaded = true;
    }
    if (loadAtlas)
    {
        g_scaleformManager->LoadAtlasDescriptors();
        g_scaleformManager->LoadIconAtlases();
    }
    s_mutex.Unlock();
}

// From src/Resources/0x005FE010_LoadModuleResourcesTask_Execute.cpp
// FUNCTION: 0x005FE010
int LoadModuleResourcesTask::Execute(float dt)
{
    ModuleResourceManager *mgr = g_clientExoApp->moduleResourceManager;
    mgr->LoadModuleResources(moduleName, 0, 0, 0);
    delete this;
    return 3;
}

// Globals the exe builds at start-up: named by address, no code of ours reads them yet. Where a line says so, the unit
// is not proven. reads them yet.
MapWithDescriptor DAT_00c35060((LocString()));
MapWithDescriptor DAT_00c35098((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c350d0((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c35108((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c351ac((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c351e4((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3521c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c35260((LocString()));
MapWithDescriptor DAT_00c35298((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c352d0((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c35308((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c353bc((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c353f4((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3542c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c35464((LocString()));
MapWithDescriptor DAT_00c35748((LocString()));
MapWithDescriptor DAT_00c35868((LocString()));
