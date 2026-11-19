namespace ECPrivate {
struct Block {
    static void* __stdcall GetFooter(void* block);
};
}

// FUNCTION: 0x004B97F0
void* __stdcall ECPrivate::Block::GetFooter(void* block)
{
    if (block != 0) {
        return (char*)block + *(int*)block - 8;
    }
    return 0;
}
