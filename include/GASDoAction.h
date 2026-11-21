#pragma once

#include <new>

class GASExecuteTag {
public:
    virtual ~GASExecuteTag() throw() {}
    virtual void vf04(struct GAS*); virtual void vf08(void*, int); virtual void vf0c(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20();
};

struct GASActionBuffer;
struct GASRefTarget;
struct GASRefVtbl { void* slot0; void (__fastcall *release)(GASRefTarget*, int); };
struct GASRefTarget { int unk0, unk4; GASRefVtbl* vt; };
struct ActionData;
struct GASRefHolder {
    ActionData* p;
    GASRefHolder() : p(0) {}
    __forceinline ~GASRefHolder() throw() { if (p) ((GASRefTarget*)p)->vt->release((GASRefTarget*)p, 0); }
    operator ActionData*() const { return p; }
    ActionData* operator->() const { return p; }
};

struct ActionData { char pad[0x10]; char* text; unsigned size; };

struct GASActionBuffer {
    int unk0, unk4, unk8;
    GASActionBuffer(void*, ActionData*) throw();

};

struct GAS {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual char* f5c();
    void FUN_00967090(GASActionBuffer*, int);
};

typedef ActionData BufferData;

struct Loader;

class GASDoAction : public GASExecuteTag {
public:
    virtual void vf04(class GAS*);
    virtual void vf08(void*, int);
    virtual void vf18();

    GASDoAction() {}
    void FUN_00937ED0(void*);
    static void __stdcall FUN_009380D0(Loader*, int*);
    GASRefHolder unk4;
};

namespace GMemory {
void* __stdcall Alloc(unsigned int);
}

struct RefVtable { void* unk0; void (__fastcall *release)(GASActionBuffer*, int); };
struct FUN_00917220 { unsigned char* current; unsigned remaining; };
void* __fastcall FUN_00917640(FUN_00917220*, unsigned, unsigned);

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};

struct Context {
    void FUN_00967090(GASActionBuffer*, int);
    char pad0[0x10];
    FUN_00917220 allocator;
    char pad18[0x74-0x18];
    int unk74;
};

struct Loader {
    char pad0[0x1c];
    int unk1C[3];
    Context* unk28;
    char pad2C[0x2e4-0x2c];
    int unk2E4;
    char pad2E8[4];
    GArrayDataBase<GASDoAction*> unk2EC[3];
    void* unk310;
};

void __cdecl FUN_009105E0(void*, const char*, int);
void __cdecl FUN_00933CF0(void*, const char*, int);
