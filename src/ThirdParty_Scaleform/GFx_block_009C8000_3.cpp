
namespace GRenderer { class Cxform { public: Cxform(); float f[8]; }; }
struct Ref;
struct RefTarget { void* unk0; void (__fastcall *unk4)(Ref*, int); };
struct Ref { int unk0, unk4; RefTarget* unk8; };
struct Source { void FUN_00939640(Ref**, int); };
struct Input { int pad0[30]; Source* unk78; };
class GASObject {
public:
    GASObject(int);
    void vfunction16(Source**, Ref*);
    int pad0[12];
};
class GASColorTransformObject;
struct CTMid : public GASObject {
    __forceinline CTMid();
};
class GASColorTransformObject : public CTMid {
public:
    static int vftable;
    static int vftable_at_10;
    GASColorTransformObject(Input*);
    GRenderer::Cxform cx;
};
__forceinline CTMid::CTMid() : GASObject(0) {
    *(int*)this = (int)&GASColorTransformObject::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASColorTransformObject::vftable_at_10;
}
// Initializes a color transform object from the input's source and releases the acquired reference.

class GASExternalInterface {
public:
    GASExternalInterface(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASExternalInterfaceCtorFunction {
public:
    GASExternalInterface* vfunction13(int arg);
};

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASExternalInterface;
class GASEnvironment;
class GASExternalInterfaceProto : public GASPrototype<GASExternalInterface, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASExternalInterfaceProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
extern int DAT_00B54C48;

class RefThing { public: int* FUN_00419080(); };
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);

// Initializes the state and retains its supplied reference.

// From src/ThirdParty_Scaleform/0x009C8A00_FUN_009C8A00.cpp
// FUNCTION: 0x009C8A00
GASColorTransformObject::GASColorTransformObject(Input* input) {
    Source** source = &input->unk78;
    (*source)->FUN_00939640((Ref**)&input, 0x10);
    ((GASObject*)((char*)this + 0x10))->vfunction16(source, (Ref*)input);
    Ref* ref = (Ref*)input;
    if (ref) ref->unk8->unk4(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009CBB80_FUN_009CBB80.cpp
// FUNCTION: 0x009CBB80
GASExternalInterface* GASExternalInterfaceCtorFunction::vfunction13(int arg)
{
    GASExternalInterface* p = (GASExternalInterface*)GMemory::Alloc(0x30);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASExternalInterface(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009CBBB0_FUN_009CBBB0.cpp
// FUNCTION: 0x009CBBB0
GASExternalInterfaceProto::GASExternalInterfaceProto(int* a, int b, int c)
    : GASPrototype<GASExternalInterface, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASExternalInterfaceProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASExternalInterfaceProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B54C48, b);
}

// From src/ThirdParty_Scaleform/0x009CBF60_FUN_009CBF60.cpp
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
