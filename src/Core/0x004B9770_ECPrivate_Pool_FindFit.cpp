namespace ECPrivate {
class Pool {
public:
    static void* __stdcall FindFit(void* block, unsigned int size, unsigned int align);
};
}

// FUNCTION: 0x004B9770
void* __stdcall ECPrivate::Pool::FindFit(void* block, unsigned int size, unsigned int align)
{
    unsigned int* p = (unsigned int*)block;
    __int64 wide = (int)((1u << align) - 1);
    unsigned int* best = 0;
    while (p != 0) {
        unsigned int avail = *p;
        unsigned int pad = (((unsigned int)wide - (unsigned int)p) - 0xf) & (unsigned int)wide;
        pad += 0x18;
        if (avail >= pad + size) {
            unsigned int rem = avail - pad;
            if (rem == size) {
                return p;
            }
            if ((best == 0 || avail < *best) && rem > size) {
                best = p;
            }
        }
        p = (unsigned int*)p[2];
    }
    return best;
}
