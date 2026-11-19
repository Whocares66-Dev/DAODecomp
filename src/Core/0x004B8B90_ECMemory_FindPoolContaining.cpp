namespace ECPrivate {
struct Pool {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C(void* ptr);
    char pad0[0xd4];
    int poolId;
};
}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    ECPrivate::Pool* FindPoolContaining(void* ptr);
};

// FUNCTION: 0x004B8B90
ECPrivate::Pool* ECMemory::FindPoolContaining(void* ptr)
{
    unsigned int i = 0;
    do {
        if (pools[i] != 0) {
            if (pools[i]->vf3C(ptr)) {
                return pools[i];
            }
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}
