#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef void (__thiscall *Callback)(void*, void*, int, int);
typedef int* (__thiscall *GetObject)(void*);
extern int* DAT_00C1D9E4;
extern int __cdecl FUN_00427DB0(int*);
extern int __cdecl FUN_00428870(int*);
typedef void* (__thiscall *AllocatorCall)(void*, unsigned, int);
extern void** DAT_00C1D9E0;

// From src/ThirdParty_Fesl/0x004280D0_FUN_004280D0.cpp
// FUNCTION: 0x004280D0
void __fastcall FUN_004280D0(void* self, void*, int a, int b, int length, int d)
{
    if (length <= 0) length = *(int*)((char*)self + 0x114);
    (*(Callback**)self)[1](self, (char*)self + 0xd0, length, d);
}

// From src/ThirdParty_Fesl/0x00428160_FUN_00428160.cpp
// FUNCTION: 0x00428160
struct FeslThing {
    int pad[0xd0 / 4];
    char text[0x40];
    int pad110;
    int value;
    void Set(char* source, int v);
};

void FeslThing::Set(char* source, int v)
{
    strncpy(text, source, 0x40);
    value = v;
}

// From src/ThirdParty_Fesl/0x00428460_FUN_00428460.cpp
// FUNCTION: 0x00428460
int __fastcall FUN_00428460(int* self)
{
    return ((GetObject)(*(int**)(self + 1))[3])(self + 1)[0x38];
}

// From src/ThirdParty_Fesl/0x00428B40_FUN_00428B40.cpp
// FUNCTION: 0x00428B40
int __fastcall FUN_00428B40(int* object)
{
    typedef int* (__thiscall *Method)(int*);
    return (((Method*)object[1])[3])(object + 1)[0x3d];
}

// From src/ThirdParty_Fesl/0x00429B20_FUN_00429B20.cpp
// FUNCTION: 0x00429B20
void FUN_00429B20()
{
    int* object = DAT_00C1D9E4;
    int result = FUN_00427DB0(DAT_00C1D9E4);
    object[0x94 / 4] = result;
}

// From src/ThirdParty_Fesl/0x00429B40_FUN_00429B40.cpp
// FUNCTION: 0x00429B40
void FUN_00429B40()
{
    int* object = DAT_00C1D9E4;
    int result = FUN_00428870(DAT_00C1D9E4);
    object[0xAC / 4] = result;
}

// From src/ThirdParty_Fesl/0x0042A210_FUN_0042A210.cpp
// FUNCTION: 0x0042A210
unsigned int* LowerBoundU32(unsigned int* first, unsigned int* last, const unsigned int& val)
{
    int count = last - first;
    while (count > 0) {
        int half = count >> 1;
        unsigned int* mid = first + half;
        if (*mid < val) {
            first = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

// From src/ThirdParty_Fesl/0x0042A2D0_FUN_0042A2D0.cpp
// FUNCTION: 0x0042A2D0
void* __stdcall FUN_0042A2D0(unsigned count)
{
    if (count) {
        unsigned size = count * 0x5c;
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) return ((AllocatorCall*)(*DAT_00C1D9E0))[7](DAT_00C1D9E0, size, 0);
        return malloc(size);
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x0042A380_FUN_0042A380.cpp
// FUNCTION: 0x0042A380
void __fastcall FUN_0042A380(void* self, void*, int arg) {
    void (__thiscall *fn)(void*, int, void*) = (*(void (__thiscall***)(void*, int, void*))self)[6];
    int buffer[4];
    *(char*)buffer = 0;
    fn(self, arg, buffer);
}
