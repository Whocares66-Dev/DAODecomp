namespace ECPrivate {
class Block {
public:
    static void* __stdcall GetFooter(void* block);
    void SetFooter(void* block, unsigned int size, unsigned int tag);
};

class Pool {
public:
    virtual ~Pool();
    void GrowBlock(void* block, int delta);
};
}

__declspec(noinline) void* __stdcall ECPrivate::Block::GetFooter(void* block)
{
    if (block != 0) {
        return (char*)block + *(int*)block - 8;
    }
    return 0;
}

// FUNCTION: 0x004BA070
void ECPrivate::Pool::GrowBlock(void* block, int delta)
{
    if (block != 0) {
        void* footer = ECPrivate::Block::GetFooter(block);
        *(unsigned int*)block += delta;
        reinterpret_cast<ECPrivate::Block*>(this)->SetFooter(block, *(unsigned int*)block, *(unsigned int*)((char*)footer + 4));
    }
}
