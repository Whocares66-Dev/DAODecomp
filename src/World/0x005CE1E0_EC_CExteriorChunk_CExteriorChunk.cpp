#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
// The tile header has partial definitions for the owner and placement records.
#define CExteriorChunk ChunkTileOwner
#define ModelPlacement ChunkTilePlacement
#include "EC/ChunkTile.h"  // verified class header (tools/adopt.py)
#undef ModelPlacement
#undef CExteriorChunk
namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeMemory);
};
}

namespace std {
template<> struct vector<EC::ChunkTile*> {
    int unk0;
    EC::ChunkTile** first;
    EC::ChunkTile** last;
    EC::ChunkTile** end;
    static EC::ChunkTile* s_default;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    EC::ChunkTile*& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    EC::ChunkTile*& At(unsigned i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}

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
    std::wstring name;
    int detailRefs[2];
    std::wstring names[2];
    std::vector<ChunkTile*> chunks;
    EC::ModelPlacementArray placements;
};
}

// FUNCTION: 0x005CE1E0
EC::CExteriorChunk::~CExteriorChunk()
{
    for (unsigned i = 0; i < chunks.size(); ++i) {
        delete chunks.At(i);
    }
    ((ECBase::ECDynArray<unsigned int>*)&chunks)->Clear(false);
    QueueFreeLevelMemory(0);
}
