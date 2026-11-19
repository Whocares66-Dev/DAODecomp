namespace ECPrivate {
class Pool {
public:
    int pad0[0xDC / 4];
    void* firstBlock;
    unsigned int unkE0;
    unsigned int usableSize;
    bool ContainsAddress(void* ptr);
};
}

// FUNCTION: 0x004B9740
bool ECPrivate::Pool::ContainsAddress(void* ptr)
{
    if (firstBlock != 0) {
        return ptr >= firstBlock && ptr < (void*)((char*)firstBlock + usableSize);
    }
    return false;
}
