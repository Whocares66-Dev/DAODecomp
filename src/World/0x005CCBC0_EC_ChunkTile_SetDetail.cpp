#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "FloatRamp.h"
#include <new>
void* operator_new(unsigned int size);

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* __cdecl Get();
    bool IsShuttingDown();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Stub {
int __cdecl ReturnMaxInt();
}


namespace EC {
namespace ModelPlacement { void* __cdecl CreateObject(void* placement); }

class CExteriorChunk {
public:
    void AddDetailRef(int detail);
    void ReleaseDetailRef(int level);
    bool LoadDetailRim(int detail, bool block);
};

class TileFade {
public:
    float Begin();
    int unk0;
};



class DetailRecord {
public:
    int pad0[0x2c];                // 0x000 .. 0x0AF
    int pad1[5];                   // 0x0B0 .. 0x0C3 (name)
    int flagC4;                    // 0x0C4
    int pad2[30];                  // 0x0C8 .. 0x13F
};

class ChunkTile {
public:
    DetailRecord records[2];       // 0x000 .. 0x27F
    void* detail[2];               // 0x280
    CExteriorChunk* unk288;        // 0x288
    int pad2[11];                  // 0x28C .. 0x2B7
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC
    TileFade fade;                 // 0x2C0
    FloatRamp sine;                // 0x2C4
    int pad3[2];                   // 0x2E4 .. 0x2EB
    GraphicsStructures::ConstructLightmapForExistingModelTask* task;  // 0x2EC
    int waitEvent[4];              // 0x2F0

    void RemoveOtherDetailModels(void* layout);
    void PlaceModel(void* model, void* layout, int flag);
    static void __cdecl ReplaceModelResource(void* model, void* detailRecord);
    void SetDetail(int d, void* layout, bool block);
};

// FUNCTION: 0x005CCBC0
void ChunkTile::SetDetail(int d, void* layout, bool block) {
    if (layout != 0 && *((char*)layout + 0x561) != 0) {
        d = 0;
    }
    if (d == unk2BC) {
        return;
    }
    if (records[d].flagC4 != 0 && d != 1) {
        if (!unk288->LoadDetailRim(d, block)) {
            return;
        }
    }
    unk2B8 = unk2BC;
    unk2BC = d;
    int old = unk2B8;
    void* oldModel = detail[old];
    (void)0;
    if (records[d].flagC4 == 0) {
        detail[d] = 0;
        if (unk2B8 != -1) {
            float one = 1.0f;
            float zero = 0.0f;
            sine.Begin(&zero, &one, fade.Begin());
        } else {
            RemoveOtherDetailModels(layout);
        }
        return;
    }
    if (old != -1 && oldModel != 0 &&
        ((ECBase::ECString*)records[d].pad1)->operator==(*(ECBase::ECString*)records[old].pad1)) {
        unk288->AddDetailRef(unk2BC);
        unk288->ReleaseDetailRef(unk2B8);
        detail[unk2B8] = 0;
        if (block == 1) {
            ReplaceModelResource(oldModel, &records[d]);
            PlaceModel(oldModel, layout, 0);
            return;
        }
        task = new GraphicsStructures::ConstructLightmapForExistingModelTask(&waitEvent, records[d].pad1, oldModel, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        if (!Multithreading::ThreadManager::Get()->IsShuttingDown())
            Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)task, 0);
        return;
    } else {
        unk288->AddDetailRef(unk2BC);
        if (block == 1) {
            void* m = ModelPlacement::CreateObject(&records[d]);
            PlaceModel(m, layout, 0);
            return;
        }
        task = (GraphicsStructures::ConstructLightmapForExistingModelTask*)
            new GraphicsStructures::ConstructObjectTask(
                &waitEvent, records[d].pad1, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
    }
    if (Multithreading::ThreadManager::Get()->IsShuttingDown()) {
        return;
    }
    Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)task, 0);
}

}
