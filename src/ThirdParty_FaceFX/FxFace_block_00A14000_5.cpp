#include <intrin.h>

int DAT_00C4BDCC;
int FUN_00A178D0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDD0;
int FUN_00A17AA0();
int DAT_00C4BDD4;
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

class FxFaceGraphNodeUserProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(FxArchive*);
    __forceinline void Serialize(FxArchive* ar) { v3(ar); }
    char pad4[28];
};

}}

using namespace OC3Ent::Face;

void __cdecl FUN_00A13F50(FxFaceGraphNodeUserProperty*);

void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = static_cast<unsigned*>(data);
    char* end = reinterpret_cast<char*>(fields[0]) + fields[2] * 32;
    for (char* p = reinterpret_cast<char*>(fields[0]); p != end; p += 32) {
        if (p)
            ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    FxFree(reinterpret_cast<void*>(fields[0]), fields[1] * 32);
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

__forceinline void FxSwap(FxFaceGraphNodeUserProperty*& a, FxFaceGraphNodeUserProperty*& b)
{
    FxFaceGraphNodeUserProperty* t = a;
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

    ~FxArray() { FUN_00A140E0(this); }
    FxArchive* FUN_00A14500(FxArchive*);
};

// Serializes the node properties or replaces them with properties read from the archive.

class FxFaceGraphNode {
public:
    virtual ~FxFaceGraphNode();
};
class FxGenericTargetNode : public FxFaceGraphNode {
public:
    virtual ~FxGenericTargetNode();
};

// From src/ThirdParty_FaceFX/0x00A14500_FUN_00A14500.cpp
// FUNCTION: 0x00A14500
template<>
FxArchive* FxArray<FxFaceGraphNodeUserProperty>::FUN_00A14500(FxArchive* ar)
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
            FxFaceGraphNodeUserProperty* current = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A13F50(current);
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

// From src/ThirdParty_FaceFX/0x00A15480_FUN_00A15480.cpp
// FUNCTION: 0x00A15480
FxGenericTargetNode::~FxGenericTargetNode() {}

// From src/ThirdParty_FaceFX/0x00A17980_FUN_00A17980.cpp
// FUNCTION: 0x00A17980
void FUN_00A17980()
{
  int v = DAT_00C4BDCC;
  if (v == 0) {
    v = FUN_00A178D0();
    DAT_00C4BDCC = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A17BE0_FUN_00A17BE0.cpp
// FUNCTION: 0x00A17BE0
void FUN_00A17BE0()
{
  int v = DAT_00C4BDD0;
  if (v == 0) {
    v = FUN_00A17AA0();
    DAT_00C4BDD0 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A17D90_FUN_00A17D90.cpp
// FUNCTION: 0x00A17D90
void FUN_00A17D90()
{
  int v = DAT_00C4BDD4;
  if (v == 0) {
    v = FUN_00A17CB0();
    DAT_00C4BDD4 = v;
  }
  FUN_00A0DB80(v);
}
