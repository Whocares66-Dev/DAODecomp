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
