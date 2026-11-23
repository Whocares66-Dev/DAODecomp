#include "ECBase/ECString.h"

namespace ECResMan {
class ResMan {
public:
    bool ReleaseRim(const ECBase::ECString& name);
};
ECResMan::ResMan* __cdecl Manager();
}

class IRoomLayout {
public:
    void QueueFreeLevelMemory(int level);
};

namespace EC {
class CExteriorChunk {
public:
    CExteriorChunk(int id, int cellIndex, void* name);
    virtual ~CExteriorChunk();
    virtual void vf04();
    virtual void vf08();
    int pad0[3];
    void* owner;
    int pad1[(0x300 - 0x14) / 4];
    int detailRefs[64];
    void ReleaseDetailRef(int level);
};
}

// FUNCTION: 0x005CC640
void EC::CExteriorChunk::ReleaseDetailRef(int level)
{
    if (level != 1) {
        detailRefs[level]--;
        if (detailRefs[level] <= 0) {
            detailRefs[level] = 0;
            ECBase::ECString* base = (ECBase::ECString*)&detailRefs[2];
            ECResMan::Manager()->ReleaseRim(base[level] + L".rim");
            ((IRoomLayout*)this)->QueueFreeLevelMemory(level);
        }
    }
}
