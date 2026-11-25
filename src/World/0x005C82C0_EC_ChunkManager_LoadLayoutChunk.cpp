#include "EC/ChunkManager.h"
#include "EC/CExteriorChunk.h"
#include "Graphics/ISceneInstance.h"

// FUNCTION: 0x005C82C0
void EC::ChunkManager::LoadLayoutChunk()
{
    if (layoutChunk != 0) {
        layoutChunk->Unload(this, false);
        scene->RemoveLayoutObjects(layoutChunk);
        if (layoutChunk != 0) {
            delete layoutChunk;
        }
        layoutChunk = 0;
    }
    ECBase::ECString* name = &layoutName;
    CExteriorChunk* p = NewExteriorChunk(-3, -1, *name);
    if (p != 0) {
        ECBase::ECString s = *name + L".rim";
        int st = ECResMan::Manager()->GetRimLoadState(&s);
        int c, d;
        if (st == 2 ? true : (d = p->poolIds[2], c = p->poolIds[0], ECResMan::Manager()->LoadRim(&s, true, 0, 0, -1, c, d))) {
            p->LoadRml(this);
            p->BuildTreeForests(this);
            if (p->loadState != 3) {
                layoutChunk = p;
                p->BuildVisibilityMasks(0);
            } else {
                delete p;
                return;
            }
        } else {
            delete p;
            return;
        }
    }
}