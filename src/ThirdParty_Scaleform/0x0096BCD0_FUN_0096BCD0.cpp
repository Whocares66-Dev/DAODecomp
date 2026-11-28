#include "gfx/GMemory.h"
struct Obj;
struct Info
{
    int unk0;
    void(__fastcall *destroy)(Obj *, void *);
};
struct Obj
{
    int unk0;
    int unk4;
    Info *info;
};
struct Block
{
    int pad[32];
    Block *next;
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    void Clear();
};
struct State
{
    Obj **current;
    Obj **last;
    int unk8;
    int unkC;
    GArrayDataBase<Block *> blocks;
    Block *freeBlocks;
    void Pop(unsigned n);
    void FUN_0096BCD0();
};
// Empties the segmented stack and releases its blocks.
// FUNCTION: 0x0096BCD0
void State::FUN_0096BCD0()
{
    Pop((current - last) + (blocks.size - 1) * 32);
    Obj *&top = *current;
    if (top)
        top->info->destroy(top, 0);
    Block *block = blocks.data[blocks.size - 1];
    block->next = freeBlocks;
    freeBlocks = block;
    do
    {
        Block *old = freeBlocks;
        Block *next = old->next;
        GMemory::Free(old);
        freeBlocks = next;
    } while (freeBlocks);
    blocks.Clear();
}
