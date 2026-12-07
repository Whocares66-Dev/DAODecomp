#pragma once
// sizeof 0x94 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "RIMTreeManager.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class RIMTree;

class ModuleResourceManager : public RIMTreeManager
{
  public:
    // no user-declared destructor: the compiler-generated one (0x005DB760, no vptr store) overrides slot 0, 0x005DB7D0
    void BuildTextureFolders(int quality, ECBase::ECString &texturesFolder,
                             ECBase::ECString &patchTexturesFolder);                                   // 0x005FB800
    bool GetAreaListName(ECBase::ECString *outName);                                                               // 0x005FBBD0
    bool IsPackageLoaded(ECBase::ECString *name);                                                                  // 0x005FBC10
    ModuleResourceManager();                                                                           // 0x005DB6E0
    bool SetCurrentTree(ECBase::ECString *name);                                                                   // 0x005FBAB0
    void SwitchTextureQuality(int oldQuality, int newQuality);                                         // 0x005FBD50
    void UnloadModuleResources();                                                                      // 0x005FC140
    void LoadModuleResources(ECBase::ECString moduleName, bool async, bool loadRules, bool loadAtlas); // 0x005FCE80

    ECBase::ECString loadedModuleName;                 // +0x60
    RIMTree *currentTree;                              // +0x7C structs.csv
    bool resourcesLoaded;                              // +0x80 structs.csv
    bool rulesLoaded;                                  // +0x81 structs.csv
    char pad_0082[0x2];                                // +0x82 nothing proves a field here
    ECBase::ECDynArray<ECBase::ECString> packageNames; // +0x84 structs.csv
};
typedef char
    ModuleResourceManager_off_loadedModuleName[offsetof(ModuleResourceManager, loadedModuleName) == 0x60 ? 1 : -1];
typedef char ModuleResourceManager_off_currentTree[offsetof(ModuleResourceManager, currentTree) == 0x7C ? 1 : -1];
typedef char
    ModuleResourceManager_off_resourcesLoaded[offsetof(ModuleResourceManager, resourcesLoaded) == 0x80 ? 1 : -1];
typedef char ModuleResourceManager_off_rulesLoaded[offsetof(ModuleResourceManager, rulesLoaded) == 0x81 ? 1 : -1];
typedef char ModuleResourceManager_off_packageNames[offsetof(ModuleResourceManager, packageNames) == 0x84 ? 1 : -1];
typedef char ModuleResourceManager_size[sizeof(ModuleResourceManager) == 0x94 ? 1 : -1];
