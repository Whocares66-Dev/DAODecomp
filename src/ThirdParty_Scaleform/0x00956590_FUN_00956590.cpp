#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct RCPtr { int* p; };
int** __fastcall FUN_0090F280(int**);
struct ScaleformObject { bool FUN_0094F7C0(RCPtr*, int*, unsigned char*); };
struct GASValue { unsigned char type; void FUN_00983360(); };
struct GFxLoadQueueEntryMT_LoadVars {
    char pad[12];
    void* unk0C;
    void* unk10;
    ScaleformObject* unk14;
    void* unk18;
    bool FUN_00956590();
};
void FUN_00955E30();
// Processes a completed load and releases its reference-counted result.
// FUNCTION: 0x00956590
bool GFxLoadQueueEntryMT_LoadVars::FUN_00956590() {
    RCPtr source;
    int value;
    unsigned char flag;
    FUN_0090F280(&source.p);
    ScaleformObject* object = unk14;
    if (!object->FUN_0094F7C0(&source, &value, &flag)) {
        int* p = source.p;
        if (!(InterlockedExchangeAdd((LONG*)(p + 2), -1) - 1)) GMemory::Free(p);
        return false;
    }
    if (!flag && ((GASValue*)((char*)unk10 + 0x2c))->type == 6) ((GASValue*)((char*)unk10 + 0x2c))->FUN_00983360();
    ((void (__thiscall *)(void*, void*, void*, RCPtr*, int))FUN_00955E30)(unk0C, unk10, unk18, &source, value);
    int* p = source.p;
    if (!(InterlockedExchangeAdd((LONG*)(p + 2), -1) - 1)) GMemory::Free(p);
    return true;
}



