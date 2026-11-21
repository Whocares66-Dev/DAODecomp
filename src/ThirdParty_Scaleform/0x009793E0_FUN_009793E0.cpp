#include <math.h>
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject*);
void __fastcall FUN_009E16E0(int*);
typedef void (__thiscall *Call3)(void*, void*, float, int);
typedef char (__thiscall *Call0)(void*);
typedef void (__thiscall *CallRow)(void*, unsigned, int, int);
void __fastcall FUN_009E2710(void*, int, void*, float, int);
char __fastcall FUN_009E22D0(void*);
void __fastcall FUN_009E1720(void*, int, unsigned, int, int);
typedef void* (__thiscall *GetImage)(void*, int, int);
typedef void (__thiscall *Setup)(void*, void*, float);
// Builds rows from the acquired image and releases it.
// FUNCTION: 0x009793E0
void __fastcall FUN_009793E0(char* self, int, char* volatile rows, int* arg) {
    int id = arg[1];
    void* image = (*(GetImage**)*(void**)(*(char**)arg + 12))[6](*(void**)(*(char**)arg + 12), id, 0);
    if (image) {
        float scale = (float)((1536.0 / *(int*)(self + 4)) * 0.5);
        (*(Setup**)image)[6](image, self + 0x10c, scale);
        int* p = (int*)(self + 0x9c);
        FUN_009E16E0(p);
        float factor = (float)(*(int*)(self + 4) / 1536.0);
        ((Call3)FUN_009E2710)(p, self + 0x10c, factor, -1);
        if (FUN_009E22D0(p)) {
            unsigned count = *(int*)(self + 0xf8) - *(int*)(self + 0xf0) + 1;
            int offset = *(int*)(self + 8);
            int x = (int)(float)floor((double)*(float*)(arg + 4)) + offset;
            int y = (int)(float)floor((double)*(float*)(arg + 5)) + offset;
            for (unsigned i = 0; i < count; ++i) { char* row = rows; ((CallRow)FUN_009E1720)((int*)(int* volatile&)p, i, (i + y) * *(int*)(row + 0x1c) + *(int*)(row + 0x20) + x, 1); }
        }
        FUN_00948990((RefCountedObject*)image);
    }
}






