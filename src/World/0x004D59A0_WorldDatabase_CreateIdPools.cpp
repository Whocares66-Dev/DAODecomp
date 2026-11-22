#include "WorldDatabase/IdPool.h"  // verified class header (tools/adopt.py)

void* operator new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) throw() { return p; }

namespace {
class WorldDatabase {
public:
    typedef ::WorldDatabase::IdPool IdPool;

    void CreateIdPools();
private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D59A0
void WorldDatabase::CreateIdPools()
{
    void* p0 = operator new(sizeof(IdPool));
    this->idPoolGroup0 = p0 ? new (p0) IdPool(1, 0x3fffffff) : 0;
    void* p1 = operator new(sizeof(IdPool));
    this->idPoolGroup1 = p1 ? new (p1) IdPool(0x40000000, 0x7fffffff) : 0;
    void* p2 = operator new(sizeof(IdPool));
    this->idPoolGroup2 = p2 ? new (p2) IdPool(0x80000000, 0xfffffffe) : 0;
}
}

