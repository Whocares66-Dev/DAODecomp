#include "CBWCBlowFish/Block.h"  // verified class header (tools/adopt.py)

namespace CBWCBlowFish {
class Cipher {
public:
    class State {
    public:
        int data[0x1050 / 4];
        State(Block b = Block(0, 0));
    };
    unsigned int F(unsigned int word);
    State state;
};
}

// stand-in body for 0x004E2060 (byte extract, ret 4), defined first so the
// compiler knows which registers it clobbers
__declspec(noinline) unsigned char __stdcall FUN_004E2060(unsigned int v)
{
    return (unsigned char)v;
}

__declspec(noinline) unsigned char __stdcall vfunction7(unsigned int v) { return (unsigned char)(v >> (v & 7)); }

// From src/Resources/0x004F1F00_CBWCBlowFish_F.cpp
// FUNCTION: 0x004F1F00
unsigned int CBWCBlowFish::Cipher::F(unsigned int word)
{
    int esi;
    unsigned char b;
    b = FUN_004E2060(word >> 16);
    esi = state.data[0x45c / 4 + b];
    b = FUN_004E2060(word >> 24);
    esi += state.data[0x5c / 4 + b];
    b = FUN_004E2060(word >> 8);
    esi ^= state.data[0x85c / 4 + b];
    b = FUN_004E2060(word);
    esi += state.data[0xc5c / 4 + b];
    return esi;
}

// From src/Resources/0x004F2100_CBWCBlowFish_StoreBlock.cpp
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
