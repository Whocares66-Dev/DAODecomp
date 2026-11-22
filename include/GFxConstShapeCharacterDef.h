#pragma once
#include <intrin.h>
#include <stddef.h>
#include <new>

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxState : public GRefCountBase<GFxState> {
public:
    int pad[4];
    virtual ~GFxState() throw() {}
};

class GRenderer {
public:
    int pad[2];
    struct VTable {
        void* add;
        void (__fastcall *release)(GRenderer*, int);
    } *vt;
};

class GFxRenderConfig : public GFxState {
public:
    GRenderer* renderer;
    int pad[5];
    GFxRenderConfig(void*, int, int) throw();
    ~GFxRenderConfig() throw() {
        if (renderer) renderer->vt->release(renderer, 0);
    }
};

class GNewOverrideBase {};
class GFxResource : public GNewOverrideBase {
public:
    virtual ~GFxResource() throw();                  // +0x00
    virtual void vfunction2(void*);                 // +0x04
    virtual int vf08();                            // +0x08

    int refs, unk8, unkc;
    GFxResource() throw() : refs(1), unk8(0), unkc(0x40000) {
        _ReadWriteBarrier();
    }
    void Release();
};

// These intermediate bases are present in the executable's RTTI. Their
// constructors do not write intermediate vftables in the inlined loader.
class __declspec(novtable) GFxCharacterDef : public GFxResource {};
class __declspec(novtable) GFxShapeBaseCharacterDef : public GFxCharacterDef {};

class GFxConstShapeWithStyles {
public:
    int unk0;
    float rect[4];
    char pad[0x48];
    GFxConstShapeWithStyles() throw();
    void FUN_0094CC10(void*, int, int, int);
    void FUN_00947B00(void*);
    void FUN_0094A5E0(int, float);
    void FUN_0094AA90(float, GFxRenderConfig*, float);
};

struct Input;
struct Loader;
struct Tag;
class GFxConstShapeCharacterDef : public GFxShapeBaseCharacterDef {
public:
    virtual ~GFxConstShapeCharacterDef() throw();    // +0x00
    // +0x04 is inherited from GFxResource.
    virtual int vf08();                            // +0x08
    virtual void f3();                             // +0x0C
    virtual void f4();                             // +0x10
    virtual void f5();                             // +0x14
    virtual void f6();                             // +0x18
    virtual void f7();                             // +0x1C
    virtual void f8();                             // +0x20
    virtual void f9();                             // +0x24
    virtual void vfunction11(float, GFxRenderConfig*); // +0x28
    virtual void f11();                            // +0x2C
    virtual void vfunction13(int, float);           // +0x30
    virtual void f13();                            // +0x34
    virtual void FUN_00948D20(Input*);              // +0x38
    virtual void f15();                            // +0x3C
    virtual void f16();                            // +0x40
    virtual void f17();                            // +0x44
    virtual void f18();                            // +0x48
    virtual void f19();                            // +0x4C
    virtual void f20();                            // +0x50

    static void __stdcall FUN_009117E0(Loader*, Tag*);
    // All three stand-in names (shape, resourceData, GFxResource_data) in
    // the individual matches refer to this same embedded object at +0x10.
    GFxConstShapeWithStyles shape;
};

// The loader allocates 0x6C bytes, including the 0x10-byte resource base.
typedef char GFxConstShapeCharacterDef_size_check[
    sizeof(GFxConstShapeCharacterDef) == 0x6C ? 1 : -1];

namespace GMemory {
void* __stdcall Alloc(unsigned);
}


struct ResourceKey { unsigned value; ResourceKey(unsigned v):value(v) {} ResourceKey(const ResourceKey& k):value(k.value) {} };

class ResourceTableOwner { public: void FUN_0091BB70(ResourceKey,GFxResource*); };

void __cdecl FUN_009105E0(char*,const char*,...);

class Stream { public: char pad[0x15]; char flag; char pad16[0x12]; int pos,end,base; unsigned char* data; void FUN_00915C40(int); void FUN_00916750(const float*); };

struct Config { char pad[0x14]; float value; bool flag; };

struct ConfigHolder { char pad[0x28]; Config* config; };

struct LoaderState { char pad[0x10]; ConfigHolder* holder; };

struct Loader { char pad[0x18]; LoaderState* state; char log[0xc]; ResourceTableOwner* owner; int unk2c; Stream stream; char pad68[0x2e4-0x68]; int unk2e4; char pad2e8[0x28]; Stream* current; };

struct Tag { int type, unk4, start, length; };

struct Input {
    virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
    virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
    virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void* f15();
};


extern float DAT_00AE752C;



