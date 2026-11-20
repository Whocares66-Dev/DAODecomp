class RefThing { public: int* FUN_00419080(); };
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);

// Initializes the state and retains its supplied reference.
// FUNCTION: 0x009CBF60
char* __fastcall FUN_009CBF60(char* self, void* unused, RefThing* p, int** ref) {
    FUN_00980BA0(self, unused, 0, 0);
    *(int*)(self+0xc) = 0;
    *(int*)(self+0x10) = 0;
    *(int**)(self+0x14) = 0;
    *(RefThing**)(self+0x18) = p;
    if (p) {
        int* v = p->FUN_00419080();
        int* old = *(int**)(self+0x14);
        if (old && --*old == 0) GMemory::Free(old);
        *(int**)(self+0x14) = v;
    } else *(int**)(self+0x14) = 0;
    int* value = *ref;
    *(int**)(self+0x1c) = value;
    ++value[3];
    *(int*)(self+0x20) = 0;
    *(int*)(self+0x24) = 0;
    *(int*)(self+0x28) = 0;

    *(volatile float*)(self+0x30) = 0.0f;
    *(int*)(self+0x2c) = 0;
    *(int*)(self+0x34) = 0;
    *(int*)(self+0x38) = 0;
    *(char*)(self+0x3d) = 0;
    *(char*)(self+0x3c) = 1;
    return self;
}



