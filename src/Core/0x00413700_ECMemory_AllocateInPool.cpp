namespace ECMemory {

void PushPoolId(int poolId);
void PopPoolId(int poolId) throw();
void* Allocate(unsigned int size, int flags);

struct PoolScope {
    int poolId;
    PoolScope(int id) : poolId(id) { PushPoolId(id); }
    ~PoolScope() { PopPoolId(poolId); }
};

void* __cdecl AllocateInPool(unsigned int size, int poolId, void* file, int line);

}

// FUNCTION: 0x00413700
void* __cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, void* file, int line)
{
    ECMemory::PoolScope scope(poolId);
    return ECMemory::Allocate(size, -1);
}
