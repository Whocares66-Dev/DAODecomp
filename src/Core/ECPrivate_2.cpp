
namespace ECPrivate {
class Pool {
public:
    int CreateSubPool(int a0, int a1, int a2, int a3);
};
}

namespace ECPrivate {
class BlockPool {
public:
    int pad0[0xEC / 4];
    unsigned int unkEC;
    bool SetSubPoolGranule(unsigned int size);
};
}

// From src/Core/0x004B9810_ECPrivate_Pool_CreateSubPool.cpp
// FUNCTION: 0x004B9810
int ECPrivate::Pool::CreateSubPool(int a0, int a1, int a2, int a3)
{
    return -1;
}

// From src/Core/0x004BB600_ECPrivate_BlockPool_SetSubPoolGranule.cpp
// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    unkEC = size;
    return true;
}
