#include "CCArea.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "EC/ChunkManager.h"
#include "Resources.h"

inline Resources::~Resources() { Release(); }

// FUNCTION: 0x0067F290
bool CCArea::LoadLayout(void* are_gff) {
    int success = 0;
    layoutName = ReadFieldCExoString(are_gff, "Layout", &success, L"");
    if (g_clientExoApp->GetModule() != 0 && !g_clientExoApp->GetModule()->unk174) {
        ECBase::ECString rim = layoutName + L".rim";
        ECResMan::Manager()->LoadRim(&rim, false, 0, 0, -1, -1, -1);
    }
    EC::ChunkManager* layout = chunkManager_658;
    if (layout != 0) {
        unsigned int id = CGameObject_data.Get();
        bool loaded = layout->Load(&layoutName, id);
        Resources res(layout->res420);
        if (loaded) {
            LoadPathfindExport(&res);
            LoadLevelPhysics(&res);
        }
        return loaded;
    }
    return false;
}
