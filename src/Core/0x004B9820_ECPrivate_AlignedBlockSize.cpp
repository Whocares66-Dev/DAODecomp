namespace ECPrivate {
class Pool {
public:
    static unsigned int __stdcall AlignedBlockSize(unsigned int size, unsigned int shift);
};
}

// FUNCTION: 0x004B9820
unsigned int __stdcall ECPrivate::Pool::AlignedBlockSize(unsigned int size, unsigned int shift)
{
    __int64 mask = (int)((1 << shift) - 1);
    return ((unsigned int)mask + size + 0x10) & ~(unsigned int)mask;
}
