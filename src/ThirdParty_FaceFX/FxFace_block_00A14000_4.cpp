#include <intrin.h>

int DAT_00C4BDC4;
int FUN_00A16310();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDC8;
int FUN_00A17230();
extern volatile int DAT_00C4BDCC;
int FUN_00A178D0();
extern volatile int DAT_00C4BDD0;
int FUN_00A17AA0();
extern volatile int DAT_00C4BDD4;
int FUN_00A17CB0();

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);

class FxArchive {
public:
    int unk0;
    int mode;
    unsigned GetDword_0x10();
    FxArchive* FUN_00A0E2E0(void*);
    FxArchive* FUN_00A0E350(unsigned*);
};

class FxFaceGraphNodeLink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(FxArchive*);
    __forceinline void Serialize(FxArchive* ar) { v3(ar); }
    char pad4[32];
};

}}

using namespace OC3Ent::Face;

void __cdecl FUN_00A13F00(FxFaceGraphNodeLink*);

void __fastcall FUN_00A14080(void* data)
{
    unsigned* fields = static_cast<unsigned*>(data);
    char* end = reinterpret_cast<char*>(fields[0]) + fields[2] * 36;
    for (char* p = reinterpret_cast<char*>(fields[0]); p != end; p += 36) {
        if (p)
            ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    FxFree(reinterpret_cast<void*>(fields[0]), fields[1] * 36);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

template<class T>
__forceinline void FxSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

__forceinline void FxSwap(FxFaceGraphNodeLink*& a, FxFaceGraphNodeLink*& b)
{
    FxFaceGraphNodeLink* t = a;
    _WriteBarrier();
    a = b;
    _WriteBarrier();
    b = t;
}

namespace OC3Ent { namespace Face {
template<class T>
class FxArray {
public:
    T* data;
    unsigned capacity, size;

    __forceinline FxArray(unsigned n)
    {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }

    ~FxArray() { FUN_00A14080(this); }
    FxArchive* FUN_00A143A0(FxArchive*);
};

// Serializes the node links or replaces them with links read from the archive.

class FxNamedObject { public: virtual ~FxNamedObject(); int unk04; FxNamedObject(const FxNamedObject&); };
struct BoneTail { int unk24, unk28, unk2C; };
class FxBone : public FxNamedObject {
public:
 int unk08,unk0C,unk10,unk14,unk18,unk1C,unk20;
 BoneTail tail;
 FxBone(const FxBone& other);
};

// From src/ThirdParty_FaceFX/0x00A143A0_FUN_00A143A0.cpp
// FUNCTION: 0x00A143A0
template<>
FxArchive* FxArray<FxFaceGraphNodeLink>::FUN_00A143A0(FxArchive* ar)
{
    if (ar->GetDword_0x10() < 0x6a4 && (ar->mode == 0 || ar->mode == 1)) {
        int version = 0;
        ar->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            data[i].Serialize(ar);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            FxFaceGraphNodeLink* current = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A13F00(current);
                current->v3(ar);
                ++i;
                ++current;
            } while (i < count);
        }
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        unsigned n = size;
        size = count;
        tmp.size = n;
    }
    return ar;
}

}}

// From src/ThirdParty_FaceFX/0x00A14B50_FUN_00A14B50.cpp
// FUNCTION: 0x00A14B50
FxBone::FxBone(const FxBone& other) : FxNamedObject(other) {
 unk08=other.unk08; unk0C=other.unk0C; unk10=other.unk10; unk14=other.unk14;
 unk18=other.unk18; unk1C=other.unk1C; unk20=other.unk20;
 tail = other.tail;
}

// From src/ThirdParty_FaceFX/0x00A166F0_FUN_00A166F0.cpp
// FUNCTION: 0x00A166F0
void FUN_00A166F0()
{
  int v = DAT_00C4BDC4;
  if (v == 0) {
    v = FUN_00A16310();
    DAT_00C4BDC4 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A172E0_FUN_00A172E0.cpp
// FUNCTION: 0x00A172E0
void FUN_00A172E0()
{
  int v = DAT_00C4BDC8;
  if (v == 0) {
    v = FUN_00A17230();
    DAT_00C4BDC8 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A17960_FUN_00A17960.cpp
// FUNCTION: 0x00A17960
void FUN_00A17960()
{
    if (DAT_00C4BDCC == 0) {
        DAT_00C4BDCC = FUN_00A178D0();
    }
}

// From src/ThirdParty_FaceFX/0x00A17BC0_FUN_00A17BC0.cpp
// FUNCTION: 0x00A17BC0
void FUN_00A17BC0()
{
    if (DAT_00C4BDD0 == 0) {
        DAT_00C4BDD0 = FUN_00A17AA0();
    }
}

// From src/ThirdParty_FaceFX/0x00A17D70_FUN_00A17D70.cpp
// FUNCTION: 0x00A17D70
void FUN_00A17D70()
{
    if (DAT_00C4BDD4 == 0) {
        DAT_00C4BDD4 = FUN_00A17CB0();
    }
}
