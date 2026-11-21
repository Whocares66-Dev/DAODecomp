namespace ECPrivate {
struct Block {
    void* __thiscall GetFooter(void* block);
    bool __thiscall TryMerge(void* a, void* b);
};
}

// callee body (matched elsewhere at 0x004B97F0), kept so the call preserves edx
__declspec(noinline) void* __thiscall ECPrivate::Block::GetFooter(void* block)
{
    if (block != 0) {
        return (char*)block + *(int*)block - 8;
    }
    return 0;
}

// FUNCTION: 0x004B9A00
bool __thiscall ECPrivate::Block::TryMerge(void* a, void* b)
{
    unsigned int block;
    unsigned int other;
    if ((unsigned int)b < (unsigned int)a) {
        block = (unsigned int)b;
        other = (unsigned int)a;
    } else {
        block = (unsigned int)a;
        other = (unsigned int)b;
    }
    if (block != 0 && other != 0 && block + *(unsigned int*)block == other) {
        unsigned int size = *(unsigned int*)other + *(unsigned int*)block;
        *(unsigned int*)block = size;
        unsigned int* footer = (unsigned int*)GetFooter((void*)block);
        *footer = size;
        return true;
    }
    return false;
}
