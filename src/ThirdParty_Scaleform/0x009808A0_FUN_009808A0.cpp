#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; char text[1]; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Obj { void* FUN_0090FCC0(void*); };
struct FUN_009804B0Receiver { char pad[0x14]; int FUN_009804B0(const char*); };
// Lowercases a string and looks it up, retaining the resulting entry.
// FUNCTION: 0x009808A0
void __fastcall FUN_009808A0(int* self) {
    Object lower, temp;
    ((Obj*)temp.FUN_0090F2A0((const char*)self[0]))->FUN_0090FCC0(&lower);
    Data* d = temp.data;
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
    const char* text = lower.data->text;
    FUN_009804B0Receiver* receiver = (FUN_009804B0Receiver*)self[1];
    int result = receiver->FUN_009804B0(text);
    if (result != self[1] + 0x14) {
        self[2] = result;
        if (result != (int)self) ++*(int*)(result + 0xc);
    }
    d = lower.data;
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
}


