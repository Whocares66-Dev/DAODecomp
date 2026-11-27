#pragma once
// EC::CExteriorChunk: one chunk of an exterior layout, an IRoomLayout. Size 0x370 (EC::ChunkManager::NewExteriorChunk
// 0x005C8210: push 0x370 before operator new); vftable 0x00AFFEF4 (its 32 slots: IRoomLayout.h). The overrides below
// include the folded overrides of IRoomLayout's pure virtuals and SetSeen.
#include "IRoomLayout.h"
#include "EC/ModelPlacementArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace Gff4 { class StructReader; }
namespace EC {
class ChunkManager;
class ChunkTile;

class CExteriorChunk : public IRoomLayout {
public:
    CExteriorChunk(int id, int cellIndex, const ECBase::ECString& name);  // 0x005CF790
    virtual ~CExteriorChunk();                                  // slot 0, 0x005CE1E0 (deleting 0x005CEA60)
    virtual bool IsLoaded();                                    // slot 1, 0x005CE380 (loadState == 1)
    virtual bool LoadRml(void* first, void* second);             // slot 3, 0x00821560 (Stub::ReturnTrue_8)
    virtual void* GetSceneObject(unsigned int index);           // slot 4, 0x005CE3D0 (ret 4)
    virtual void Load(int index, void* layout, bool background);  // slot 6, 0x0048D0A0 (Stub::NoOp_12)
    virtual void SetState(int state, ChunkManager* layout, int unused);  // slot 7, 0x0048D0A0 (Stub::NoOp_12)
    virtual void Unload(void* layout, int arg2);                // slot 8, 0x005CE4C0 (ret 8)
    virtual int GetIndex();                                     // slot 9, 0x005CE370
    virtual int* GetModelPlacements();                          // slot 10, 0x005CE390
    virtual int GetModelPlacementCount();                       // slot 11, 0x005CE3C0
    virtual int GetState();                                     // slot 20, 0x005CCEE0
    virtual bool CanSeeRoom(int roomNumber);                     // slot 21, 0x00722AE0 (Stub::ReturnTrue_4)
    virtual void SetSeen(int state, int immediate);               // slot 22, 0x00738C90 (Stub::NoOp_8)
    virtual void Update(float seconds, void* layout);           // slot 24, 0x005CE410 (ret 8)
    virtual bool IsLoadPending();                               // slot 29, 0x005CD2D0
    virtual void CountModelUses(void* counts);                  // slot 30, 0x005CF5A0 (ret 4)
    bool LoadTiles(ChunkManager* layout);                       // 0x005CF4D0 (ret 4)
    bool LoadTileLevel(int level, const CResRef& resource, ChunkManager* layout);  // 0x005CF030
    void LoadRml(ChunkManager* parent);                         // 0x005CEA80
    void ReadRmlHeader(Gff4::StructReader* reader, ChunkManager* parent);  // 0x005CD970
    void BuildTreeForests(ChunkManager* chunkManager);          // 0x005CBDE0
    void AddDetailRef(int index);                               // 0x005CBC70
    bool LoadDetailRim(int index, bool blocking);               // 0x005CC0D0
    bool EnsurePoolId(int index);                               // 0x00722AE0
    void ReleaseDetailRef(int index);                           // 0x005CC640

    int cellIndex;                                              // +0x2E0
    ECBase::ECString name;                                      // +0x2E4
    int detailRefs[2];                                         // +0x300 (ReleaseDetailRef)
    ECBase::ECString detailNames[2];                            // +0x308 (LoadTiles)
    ECBase::ECDynArray<ChunkTile*> chunks;                      // +0x340
    ModelPlacementArray placements;                            // +0x350 (GetModelPlacements)
    int unk35C;                                                // +0x35C: cleared by the constructor
    float cutoffFade;                                          // +0x360: initialized to 1.0f and compared in Update
    char pad_0364[0xC];
};
}
typedef char EC__CExteriorChunk_off_name[offsetof(EC::CExteriorChunk, name) == 0x2E4 ? 1 : -1];
typedef char EC__CExteriorChunk_off_detailRefs[offsetof(EC::CExteriorChunk, detailRefs) == 0x300 ? 1 : -1];
typedef char EC__CExteriorChunk_off_detailNames[offsetof(EC::CExteriorChunk, detailNames) == 0x308 ? 1 : -1];
typedef char EC__CExteriorChunk_off_placements[offsetof(EC::CExteriorChunk, placements) == 0x350 ? 1 : -1];
typedef char EC__CExteriorChunk_size[sizeof(EC::CExteriorChunk) == 0x370 ? 1 : -1];
