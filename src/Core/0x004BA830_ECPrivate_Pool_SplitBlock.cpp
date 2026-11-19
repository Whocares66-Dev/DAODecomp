namespace ECPrivate {
class Block {
public:
    void SetFooter(void* block, unsigned int size, unsigned int tag);
};

class Pool {
public:
    void InitBlock(void* block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used, int unused1, int unused2);
    void* SplitBlock(void* block, unsigned int newSize);
};
}

// FUNCTION: 0x004BA830
void* ECPrivate::Pool::SplitBlock(void* block, unsigned int newSize)
{
    if (block != 0) {
        unsigned int* blk = (unsigned int*)block;
        char* rem = (char*)block + newSize;
        InitBlock(rem, *blk - newSize, 0, 0, 0, 0, -1);
        *(unsigned int*)block = newSize;
        ((ECPrivate::Block*)this)->SetFooter(block, newSize, 0);
        return rem;
    }
    return 0;
}
