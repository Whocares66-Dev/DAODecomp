class CBWCBlowFish {
public:
    class Block {
    public:
        unsigned int a;
        unsigned int b;
    };
};

__declspec(noinline) unsigned char __stdcall vfunction7(unsigned int v) { return (unsigned char)(v >> (v & 7)); }

// FUNCTION: 0x004F2100
void __stdcall CBWCBlowFish_StoreBlock(CBWCBlowFish::Block* block, unsigned char* end)
{
    unsigned int v = block->b;
    int i = 4;
    do {
        --i;
        --end;
        *end = vfunction7(v);
        v >>= 8;
    } while (i != 0);
    v = block->a;
    i = 4;
    do {
        --i;
        --end;
        *end = vfunction7(v);
        v >>= 8;
    } while (i != 0);
}
