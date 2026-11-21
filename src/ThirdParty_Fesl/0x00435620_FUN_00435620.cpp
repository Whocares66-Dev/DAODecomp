#include <string.h>
struct Stub { unsigned int GetDword_0x20(); };
int FUN_0041E7E0(int, int, int);
unsigned int __fastcall FUN_004346A0(void*, void*, Stub*);
void __fastcall FUN_004380E0(int*, void*, void (*)(), int, int, int);
void FUN_00432020();
struct Request { int type; int first[32]; int second[8]; int rest[256]; int flag; };
// This anonymous interface records only the observed slot layout, not a class name.
typedef union {
    int* words;
    struct {
        virtual void vf0();
        virtual void vf4(int, Request*);
    }* object;
} DispatchTarget;
// Handles an account response and dispatches its result.
// FUNCTION: 0x00435620
void __fastcall FUN_00435620(int* self, void*, Stub* arg, int unused) {
    int* context = (int*)self[1];
    self[4] = 0;
    char* src = *(char**)(context[31] + 12);
    unsigned int result = arg->GetDword_0x20();
    if (result == 0) {
        char flag = *((char*)self + 0x1a);
        char* src2 = src + 0x80;
        Request req;
        req.type = 2;
        if (src) strncpy((char*)req.first, src, 0x80); else *(char*)req.first = 0;
        if (src2) strncpy((char*)req.second, src2, 0x20); else *(char*)req.second = 0;
        DispatchTarget target;
        *(char*)req.rest = 0;
        *(char*)&req.flag = flag;
        target.words = (int*)self[1];
        target.object->vf4(7, &req);
        return;
    }
    if (result == 0x15) {
        result = ((unsigned int (__thiscall *)(void*, Stub*))FUN_004346A0)(self, arg);
        if (result == 0x15) return;
    }
    context = (int*)self[1];
    if (result == 0xa0 || result == 0xa3) FUN_0041E7E0(0x41434354, 0x45525252, result);
    ((void (__thiscall *)(int*, void (*)(), int, int, int))FUN_004380E0)(context[28] ? (int*)context[28] : context + 12, FUN_00432020, result, 0, 0);
}




