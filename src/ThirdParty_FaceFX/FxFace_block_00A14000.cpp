
extern volatile int DAT_00C4BDB0;
int FUN_00A13DB0();
extern volatile int DAT_00C4BDB4;
int FUN_00A14A50();

class FUN_00A14000_Class {
public:
    int pad0[14];
    int unk38;
    int FUN_00A14000(int index);
};

struct Elem {
    char pad[0x20];
    Elem* FUN_00A13BD0(Elem* other);
};
struct Node {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Copy(Node* dst);
    char pad4[0xC];
    float unk10;
    float unk14;
    int unk18;
    char pad1C[0x1C];
    Elem* elems;
    int unk3C;
    unsigned count;
    void FUN_00A12D10(void* other);
    int FUN_00A13FA0(void* key);
};

namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
struct Element { virtual void unk0(); virtual void unk4(); virtual void unk8(int); int unk4data[8]; };
struct Array { Element* data; unsigned capacity; unsigned size; };
// Destroys each element and frees the array storage.

namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
// Destroys the elements and frees their backing storage.

struct FxFaceGraphNode {
    int pad0[7];
    int unk1C;
    int FUN_00A14140(int value);
    bool vfunction7(int value);
};

namespace OC3Ent { namespace Face { struct FxName { static int* NullName; }; } }
struct Entry { int unk0; int* name; int pad[6]; };
struct Outer {
    char pad[0x38]; Entry* entries; int unk3C; unsigned count;
    __declspec(noinline) int FUN_00A13FA0(int** p);
    void FUN_00A14270(int);
    void FUN_00A14770(int);
};
__declspec(noinline) int Outer::FUN_00A13FA0(int** p) {
    for (unsigned i = 0; i < count; ++i) {
        if (!entries[i].name) entries[i].name = OC3Ent::Face::FxName::NullName;
        if (*entries[i].name == **p) return i;
    }
    return -1;
}
// Adds the value when its key is absent.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A149D0();
// Creates class metadata for FxBone.

namespace OC3Ent { namespace Face {
class FxFaceGraphNode {
public:
    virtual ~FxFaceGraphNode();
    int pad04[15];
};
class FxBone;
template<class T> class FxArray {
public:
    T* data;
    unsigned size;
    unsigned capacity;
    ~FxArray();
};
class FxBonePoseNode : public FxFaceGraphNode {
public:
    virtual ~FxBonePoseNode();
    int unk40;
    FxArray<FxBone> unk44;
};
}}

// From src/ThirdParty_FaceFX/0x00A14000_FUN_00A14000.cpp
// FUNCTION: 0x00A14000
int FUN_00A14000_Class::FUN_00A14000(int index) {
    return index * 0x20 + unk38;
}

// From src/ThirdParty_FaceFX/0x00A14010_FUN_00A14010.cpp
// FUNCTION: 0x00A14010
void Node::Copy(Node* dst) {
    if (dst) {
        dst->FUN_00A12D10(&pad4[0]);
        dst->unk10 = unk10;
        dst->unk14 = unk14;
        dst->unk18 = unk18;
        unsigned n = count;
        for (unsigned i = 0; i < n; i++) {
            Elem* e = &elems[i];
            int idx = dst->FUN_00A13FA0((char*)e + 4);
            if (idx != -1)
                dst->elems[idx].FUN_00A13BD0(e);
        }
    }
}

// From src/ThirdParty_FaceFX/0x00A14080_FUN_00A14080.cpp
// FUNCTION: 0x00A14080
void __fastcall FUN_00A14080(Array* a) {
    Element* p = a->data;
    Element* end = p + a->size;
    for (; p != end; ++p) {
        if (p) p->unk8(0);
    }
    OC3Ent::Face::FxFree(a->data, a->capacity * 36);
    a->data = 0;
    a->size = 0;
    a->capacity = 0;
}

// From src/ThirdParty_FaceFX/0x00A140E0_FUN_00A140E0.cpp
// FUNCTION: 0x00A140E0
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

// From src/ThirdParty_FaceFX/0x00A14710_FUN_00A14710.cpp
// FUNCTION: 0x00A14710
void FUN_00A14710()
{
    if (DAT_00C4BDB0 == 0) {
        DAT_00C4BDB0 = FUN_00A13DB0();
    }
}

// From src/ThirdParty_FaceFX/0x00A14750_FUN_00A14750.cpp
// FUNCTION: 0x00A14750
bool FxFaceGraphNode::vfunction7(int value) {
    ((FxFaceGraphNode*)((char*)this + 0x1c))->FUN_00A14140(value);
    return true;
}

// From src/ThirdParty_FaceFX/0x00A14770_FUN_00A14770.cpp
// FUNCTION: 0x00A14770
void Outer::FUN_00A14770(int value) {
    if (FUN_00A13FA0(reinterpret_cast<int**>(value + 4)) == -1)
        reinterpret_cast<Outer*>(reinterpret_cast<char*>(this) + 0x38)->FUN_00A14270(value);
}

// From src/ThirdParty_FaceFX/0x00A14A50_FUN_00A14A50.cpp
// FUNCTION: 0x00A14A50
OC3Ent::Face::FxClass* fun_00A14A50() {
 return new OC3Ent::Face::FxClass("FxBone", 0, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x30, FUN_00A149D0);
}

// From src/ThirdParty_FaceFX/0x00A14B10_FUN_00A14B10.cpp
// FUNCTION: 0x00A14B10
void FUN_00A14B10()
{
    if (DAT_00C4BDB4 == 0) {
        DAT_00C4BDB4 = FUN_00A14A50();
    }
}

// From src/ThirdParty_FaceFX/0x00A14EC0_FUN_00A14EC0.cpp
// FUNCTION: 0x00A14EC0 OC3Ent::Face::FxBonePoseNode::~FxBonePoseNode
OC3Ent::Face::FxBonePoseNode::~FxBonePoseNode() {}
