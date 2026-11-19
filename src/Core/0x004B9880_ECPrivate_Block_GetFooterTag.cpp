namespace ECPrivate {
struct Block {
    static void* __stdcall GetFooter(void* block);
    static unsigned int __stdcall GetFooterTag(void* block);
};
}

// FUNCTION: 0x004B9880
unsigned int __stdcall ECPrivate::Block::GetFooterTag(void* block)
{
    void* footer = GetFooter(block);
    if (footer != 0) {
        return *(unsigned int*)((char*)footer + 4);
    }
    return 0;
}
