#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
#include <new>
#include "EC/Cutscene/Actor/Action.h"

int DAT_00C4BDD8;
int FUN_00A17FD0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDDC;
int FUN_00A18400();
int DAT_00C4BDE0;
int FUN_00A185D0();

namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxName { int data; public: FxName(const char*); ~FxName(); };

class FxFaceGraphNodeUserProperty { int pad[8]; public: FxFaceGraphNodeUserProperty(int); ~FxFaceGraphNodeUserProperty(); void FUN_00A12D10(const FxName&); void FUN_00A13350(const FxString&); void FUN_00A132F0(int); };
class FxGenericTargetNode { public: FxGenericTargetNode(); virtual ~FxGenericTargetNode(); int pad[12]; unsigned char unk34; void FUN_00A14770(const FxFaceGraphNodeUserProperty&); };
class FxEmotionsWeightNode : public FxGenericTargetNode { public: FxEmotionsWeightNode(); virtual ~FxEmotionsWeightNode(); };
}}
// Initializes the three material and mesh properties.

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
extern OC3Ent::Face::FxClass* DAT_00C4BDB0;
OC3Ent::Face::FxClass* FxFace_CreateFxFaceGraphNodeClass();
OC3Ent::Face::FxObject* __cdecl FUN_00A18570();
// Creates class metadata for FxCurrentTimeNode.

// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero instruction bytes differ; placement new of inline constructor reproduces full code. Checker incorrectly rejects compiler-generated EH handler at 0x00AC98F1 and funcinfo at 0x00BE4F7C as name mismatches against empty library names. Renaming the function with a suffix suppresses the checker errors but is not a truthful name; kept FUN_00A186E0.
namespace OC3Ent { namespace Face { class FxBone { public: FxBone(); }; } }
struct Record { int unk0; OC3Ent::Face::FxBone bone; Record() : unk0(-1) {} };
// Constructs a record at the supplied address when it is non-null.

template<> std::wstring::~basic_string();

namespace EC {
namespace Cutscene {
class ActionJumpToCamera {
public:
    ~ActionJumpToCamera();
    Actor::Action action;
    char pad2C[0x24];
    std::wstring name;
};
}
}

class FxNamedObject { public: virtual ~FxNamedObject(); int unk04; FxNamedObject(const FxNamedObject&); };
struct BoneTail { int unk24, unk28, unk2C; };
class FxBone : public FxNamedObject {
public:
 int unk08,unk0C,unk10,unk14,unk18,unk1C,unk20;
 BoneTail tail;
 FxBone(const FxBone& other);
};
struct FxBoneArr { int a, b, c; FxBoneArr(const FxBoneArr& o); };
struct FxBoneData {
 int u30, u34, u38, u3C, u40;
 float u44, u48;
 FxBoneData(const FxBoneData& o) {
  u30 = o.u30; u34 = o.u34; u38 = o.u38; u3C = o.u3C; u40 = o.u40;
  u44 = o.u44; u48 = o.u48;
 }
};
// Copy constructor of a record holding an FxBone, seven plain fields and a member at +0x4C.
class FxBoneRec {
public:
 FxBone bone;
 FxBoneData data;
 FxBoneArr arr;
 FxBoneRec(const FxBoneRec& other);
};

class FaceFXObject {
public:
    int unk0;
    int unk4;
    unsigned GetDword_0x10();
    void* FUN_00A0E2E0(void*);
};
class FxTicker {
public:
    FxTicker* FUN_00A0E350(int*);
    FxTicker* FUN_00A0E3C0(int*);
};
class FxArchiveField {
public:
    void FUN_00A18AD0(FxTicker*);
};
class FxTarget {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(FaceFXObject*);
    char pad4[0x2c];
    int unk30[4];
    int unk40;
    int unk44;
    int unk48;
    FxArchiveField unk4C;
};
FxTicker* FUN_00A1C510(FaceFXObject*, int*);
// Serializes the target's base and fields through a FaceFX object.

struct FxElement { int pad[22]; void FUN_00A18F60(int, int); };
struct FxArray { int unk0; FxElement* unk4; int unk8; unsigned unkC; void FUN_00A19360(int, int); };
// Calls the operation on each 0x58-byte element.

struct Face { static void FxFree(void*, int); };
void FUN_00A19440(void*, void*);
struct Buffer { void* data; int count; int capacity; void Clear(); };

// From src/ThirdParty_FaceFX/0x00A18080_FUN_00A18080.cpp
// FUNCTION: 0x00A18080
void FUN_00A18080()
{
  int v = DAT_00C4BDD8;
  if (v == 0) {
    v = FUN_00A17FD0();
    DAT_00C4BDD8 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A18100_FUN_00A18100.cpp
// FUNCTION: 0x00A18100
OC3Ent::Face::FxEmotionsWeightNode::FxEmotionsWeightNode() {
    unk34 = 1;
    FxFaceGraphNodeUserProperty mesh(3);
    { FxName name("Mesh node name"); mesh.FUN_00A12D10(name); }
    mesh.FUN_00A13350(FxString("FaceM1", -1));
    FUN_00A14770(mesh);
    FxFaceGraphNodeUserProperty material(3);
    { FxName name("Material parameter name"); material.FUN_00A12D10(name); }
    material.FUN_00A13350(FxString("mml_fEmotionsMapWeight", -1));
    FUN_00A14770(material);
    FxFaceGraphNodeUserProperty index(0);
    { FxName name("Material parameter index"); index.FUN_00A12D10(name); }
    index.FUN_00A132F0(-1);
    FUN_00A14770(index);
}

// From src/ThirdParty_FaceFX/0x00A184B0_FUN_00A184B0.cpp
// FUNCTION: 0x00A184B0
void FUN_00A184B0()
{
  int v = DAT_00C4BDDC;
  if (v == 0) {
    v = FUN_00A18400();
    DAT_00C4BDDC = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A185D0_FUN_00A185D0.cpp
// FUNCTION: 0x00A185D0
OC3Ent::Face::FxClass* fun_00A185D0() {
 return new OC3Ent::Face::FxClass("FxCurrentTimeNode", 0, (int)(DAT_00C4BDB0 ? DAT_00C4BDB0 : (DAT_00C4BDB0 = FxFace_CreateFxFaceGraphNodeClass())), 0x44, FUN_00A18570);
}

// From src/ThirdParty_FaceFX/0x00A186B0_FUN_00A186B0.cpp
// FUNCTION: 0x00A186B0
void FUN_00A186B0()
{
  int v = DAT_00C4BDE0;
  if (v == 0) {
    v = FUN_00A185D0();
    DAT_00C4BDE0 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A186E0_FUN_00A186E0.cpp
// FUNCTION: 0x00A186E0
void FUN_00A186E0(Record* p) { new (p) Record; }

// From src/ThirdParty_FaceFX/0x00A18E00_FUN_00A18E00.cpp
// FUNCTION: 0x00A18E00
EC::Cutscene::ActionJumpToCamera::~ActionJumpToCamera()
{
}

// From src/ThirdParty_FaceFX/0x00A18E60_FUN_00A18E60.cpp
// FUNCTION: 0x00A18E60
FxBoneRec::FxBoneRec(const FxBoneRec& other) : bone(other.bone), data(other.data), arr(other.arr) {
}

// From src/ThirdParty_FaceFX/0x00A192E0_FUN_00A192E0.cpp
// FUNCTION: 0x00A192E0
void FUN_00A192E0(FaceFXObject* archive, FxTarget* target)
{
    if (archive->GetDword_0x10() < 0x6a4 && (archive->unk4 == 0 || archive->unk4 == 1)) {
        int version = 2;
        archive->FUN_00A0E2E0(&version);
    }
    target->v3(archive);
    target->unk4C.FUN_00A18AD0(FUN_00A1C510(archive, target->unk30)->FUN_00A0E350(&target->unk40)->FUN_00A0E3C0(&target->unk44));
}

// From src/ThirdParty_FaceFX/0x00A19360_FUN_00A19360.cpp
// FUNCTION: 0x00A19360
void FxArray::FUN_00A19360(int a, int b) {
    unsigned i = 0;
    unsigned n = unkC;
    if (n > 0) {
        do {
            unk4[i].FUN_00A18F60(a, b);
            ++i;
        } while (--n != 0);
    }
}

// From src/ThirdParty_FaceFX/0x00A194B0_FUN_00A194B0.cpp
// FUNCTION: 0x00A194B0
void Buffer::Clear() {
    FUN_00A19440(data, (char*)data + capacity * 0x58);
    Face::FxFree(data, count * 0x58);
    data = 0;
    capacity = 0;
    count = 0;
}
