namespace ECPrivate {
struct Block {
    static void* __stdcall GetFooter(void* block);
    static void __stdcall SetFooter(void* block, unsigned int size, unsigned int tag);
};
}

// FUNCTION: 0x004B9A50
void __stdcall ECPrivate::Block::SetFooter(void* block, unsigned int size, unsigned int tag)
{
    unsigned int* footer = (unsigned int*)GetFooter(block);
    footer[0] = size;
    footer[1] = tag;
}
