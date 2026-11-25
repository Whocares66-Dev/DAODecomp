#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
// The tile header has partial definitions for the owner and placement records.
#define CExteriorChunk ChunkTileOwner
#define ModelPlacement ChunkTilePlacement
#include "EC/ChunkTile.h"  // verified class header (tools/adopt.py)
#undef ModelPlacement
#undef CExteriorChunk

template<> __declspec(nothrow) void std::vector<EC::ChunkTile*>::_Tidy();  // out of line in the exe
template<> inline ECBase::ECDynArray<EC::ChunkTile*>::~ECDynArray() {}  // the exe calls vector::_Tidy itself

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    int pad0[(0x2e4 - 4) / 4];
    void QueueFreeLevelMemory(int level);
};

namespace EC {
class CExteriorChunk : public IRoomLayout {
public:
    virtual ~CExteriorChunk();
    virtual bool IsLoaded();
    ECBase::ECString name;
    int detailRefs[2];
    ECBase::ECString names[2];
    ECBase::ECDynArray<ChunkTile*> chunks;
    EC::ModelPlacementArray placements;
};
}

// FUNCTION: 0x005CE1E0
EC::CExteriorChunk::~CExteriorChunk()
{
    for (unsigned i = 0; i < chunks.InlineSize(); ++i) {
        delete chunks[i];
    }
    chunks.Clear(false);
    QueueFreeLevelMemory(0);
}
