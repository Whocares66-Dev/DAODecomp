#include "gfx/GMemory.h"

struct GFxWithStackBuf
{
    void *ptr;
    int size, capacity;
    __declspec(noalias) void Resize(int); // 0x00934BF0
};

struct GFxActionBufData
{
    int pad[5];
    int byteLen;
};

struct GFxActionExecOwner
{
    int pad[4];
    GFxActionBufData *bufData;
    __declspec(noalias) void FUN_0093DF70(int, int, int, int, GFxWithStackBuf *, int);
    __forceinline void RunRange(int arg, int value, GFxWithStackBuf *local)
    {
        local->ptr = 0;
        local->size = 0;
        local->capacity = 0;
        FUN_0093DF70(arg, 0, value, 0, local, 0);
    }
    __forceinline void *RunActionBuffer(int arg, int value)
    {
        GFxWithStackBuf local;
        RunRange(arg, value, &local);
        local.Resize(0);
        return local.ptr;
    }
    void Execute(int);
};

// Executes an action buffer using a temporary with-stack and frees its buffer.
// From src/ThirdParty_Scaleform/0x00943160_FUN_00943160.cpp
// FUNCTION: 0x00943160
void GFxActionExecOwner::Execute(int arg)
{
    void *ptr = RunActionBuffer(arg, bufData->byteLen);
    if (ptr)
        GMemory::Free(ptr);
}
