namespace ECPrivate {
struct Pool {
    char pad0[0xd4];
    int poolId;
};
}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    void* FindPoolById(int id);
};

// FUNCTION: 0x004B9100
void* ECMemory::FindPoolById(int id)
{
    unsigned int i = 0;
    while (pools[i] == 0 || pools[i]->poolId != id) {
        i = i + 1;
        if (i >= 4) {
            return 0;
        }
    }
    return pools[i];
}
