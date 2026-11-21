// Candidate for 0x0084AA60 TexManager::PendingLoads::PendingLoads.

#include "TexManager/TextureLoadTaskPool.h"  // verified class header (tools/adopt.py)
class StringMap {
public:
    int pad0[0x12];
    StringMap(int pred);
    ~StringMap();
};

namespace TexManager {


class PendingLoads : public StringMap {
public:
    PendingLoads();
    TextureLoadTaskPool pool;
};
}

// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap(0), pool(0x400)
{
}
