#include <new>

int DAT_00C4BD50;
int FUN_00A0B8A0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BD58;
int FUN_00A0D1A0();
int DAT_00C4BD54;
int FUN_00A0D880();

namespace OC3Ent { namespace Face {
struct FxName { int* value; FxName& operator=(const FxName&); static const FxName NullName;
 __forceinline bool Equals(const FxName& other) {
  if(value) return *value==*other.value;
  value=NullName.value;
  return *value==*other.value;
 } };
struct Node { char pad[4]; FxName name; char pad8[0x3c]; float a,b; char pad4c[0xc]; };
struct Nodes { char pad[4]; Node* data; int unk8; unsigned count; };
struct FxFaceGraph { void* data; void Update(float, void*, void*); };
struct Actor { char pad[0xc]; Nodes nodes; char pad1c[0x20]; };
struct Curve { char pad[0x20]; float FUN_00A16890(float); };
struct Pair { FxName name; float value; };
struct Anim { char pad[0xc]; Curve* curves; int unk10; unsigned count; char pad18[0x10]; Pair* pairs; int unk2c; unsigned pairCount; };
struct FaceFXObject { int FUN_00A1AB50(FxName*); };
class FxActorInstance {
public:
 char pad0[8]; Actor* actor; char padc[4]; FxName name10,name14; Anim* anim; char pad1c[4]; double unk20; float unk28,unk2c; unsigned char unk30,unk31; char pad32[2]; int unk34; int buf38[3]; bool unk44;
 bool PlayAnim(const FxName&,const FxName&,bool);
 void FUN_00A0B9E0(int,float,float,int,float,float);
 void PlayAnimAt(const FxName&,const FxName&,float);
};
}}
using namespace OC3Ent::Face;

struct FxStream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Read(void* buf, int bytes);
    virtual void Write(void* buf, int bytes);
};

struct FxArchive {
    FxStream* stream;
    int mode;
    int swapMode;
    char active;

    void FUN_00A0C790(void* buf, int count);
    void FUN_00A0C900(void* buf, int count);
};

// Reads or writes count 4-byte values, byte-swapping them when required.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }

struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

struct FaceFXRefEntry {
    FaceFXRefPtr ref;
    float value;
};

struct FaceFXArrayBase { ~FaceFXArrayBase(); };
struct FaceFXRefArray {
    FaceFXRefEntry* data;
    unsigned int capacity;
    unsigned int size;
    FaceFXArrayBase tail;
    FaceFXRefArray(const FaceFXRefArray& other);
    unsigned int AllocEntries(unsigned int n)
    {
        FaceFXRefEntry* p;
        if (n == 0)
            p = 0;
        else
            p = (FaceFXRefEntry*)OC3Ent::Face::FxAlloc(n * 8);
        data = p;
        return n;
    }
};

// Copy constructor of an array of (reference-counted pointer, float) pairs.

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero instruction bytes differ. Placement new FxAnim produces exact EH frame and constructor call. Checker falsely interprets FUN_00A0D7C0 embedded in compiler-generated EH handler and funcinfo symbols as their target address, reporting name mismatches at 0x00AC98F1 and 0x00BE4F7C; 24 repeat checks confirmed the same result.
namespace OC3Ent { namespace Face { class FxAnim { public: FxAnim(); }; } }
// Constructs an animation in the supplied storage.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, int, FxClass*, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl CreateObject();
// Creates metadata for FxAnim.

struct FaceFXNode {
    int pad0[2];
    FaceFXNode* next;
    bool contains(FaceFXNode* target);
};

// From src/ThirdParty_FaceFX/0x00A0C080_FUN_00A0C080.cpp
// FUNCTION: 0x00A0C080
void FUN_00A0C080()
{
  int v = DAT_00C4BD50;
  if (v == 0) {
    v = FUN_00A0B8A0();
    DAT_00C4BD50 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A0C370_OC3Ent_Face_FxActorInstance_PlayAnimAt.cpp
// FUNCTION: 0x00A0C370
void FxActorInstance::PlayAnimAt(const FxName& group, const FxName& animation, float time) {
 PlayAnim(group,animation,false);
 FUN_00A0B9E0(6,0,0,-1,0,0);
 if (anim) {
  Nodes* nodes = &actor->nodes;
  unsigned i;
  unsigned count = nodes->count;
  for(i=0;i<count;i++) nodes->data[i].b=nodes->data[i].a;
  unsigned pairs = anim->pairCount;
  for(i=0;i<pairs;i++) {
   Pair& pair=anim->pairs[i];
   float value = pair.value;
   unsigned n = nodes->count;
   unsigned j;
   for(j=0;j<n;j++) {
    FxName& name=nodes->data[j].name;
    bool equal=name.Equals(pair.name);
    if(equal) { if(j != 0xffffffff) nodes->data[j].b=value; break; }
   }

  }
  FxFaceGraph* graph=(FxFaceGraph*)((char*)actor+0x3c);
  unsigned curves = anim->count;
  for(i=0;i<curves;i++) {
   Curve* curve=&anim->curves[i];
   int index=((FaceFXObject*)graph)->FUN_00A1AB50((FxName*)((char*)curve+4));
   if(index!=-1) { float* dest=(float*)((char*)graph->data+index*0x48); dest[6]=curve->FUN_00A16890(time); }
  }
  graph->Update(time,buf38,&unk44);
 }
 name10=FxName::NullName; name14=FxName::NullName;
 unk20=-2147483648.0; unk28=-2147483648.0f; anim=0; unk30=0; unk2c=-2147483648.0f; unk31=0; unk34=2;
}

// From src/ThirdParty_FaceFX/0x00A0C900_FUN_00A0C900.cpp
// FUNCTION: 0x00A0C900
void FxArchive::FUN_00A0C900(void* buf, int count)
{
    if (active) {
        bool writing = (mode == 4 || mode == 2 || mode == 3);
        if (writing) {
            if (swapMode == 1) {
                FUN_00A0C790(buf, count);
            }
            stream->Write(buf, count * 4);
        } else {
            stream->Read(buf, count * 4);
        }
        if (swapMode == 1) {
            FUN_00A0C790(buf, count);
        }
    }
}

// From src/ThirdParty_FaceFX/0x00A0CD40_FUN_00A0CD40.cpp
// FUNCTION: 0x00A0CD40
FaceFXRefArray::FaceFXRefArray(const FaceFXRefArray& other)
    : capacity(AllocEntries(other.size)), size(0)
{
    for (; size < other.size; )
    {
        const FaceFXRefEntry* s = other.data + size;
        FaceFXRefEntry* d = data + size;
        new (d) FaceFXRefEntry(*s);
        ++size;
    }
}

// From src/ThirdParty_FaceFX/0x00A0D250_FUN_00A0D250.cpp
// FUNCTION: 0x00A0D250
void FUN_00A0D250()
{
  int v = DAT_00C4BD58;
  if (v == 0) {
    v = FUN_00A0D1A0();
    DAT_00C4BD58 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A0D7C0_FUN_00A0D7C0.cpp
// FUNCTION: 0x00A0D7C0
void FUN_00A0D7C0(OC3Ent::Face::FxAnim* p) { new (p) OC3Ent::Face::FxAnim; }

// From src/ThirdParty_FaceFX/0x00A0D880_FUN_00A0D880.cpp
// FUNCTION: 0x00A0D880
OC3Ent::Face::FxClass* fun_00A0D880() {
 return new OC3Ent::Face::FxClass("FxAnim", 6, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0()), 0x54, CreateObject);
}

// From src/ThirdParty_FaceFX/0x00A0DB30_FUN_00A0DB30.cpp
// FUNCTION: 0x00A0DB30
void FUN_00A0DB30()
{
  int v = DAT_00C4BD54;
  if (v == 0) {
    v = FUN_00A0D880();
    DAT_00C4BD54 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A0DBA0_FUN_00A0DBA0.cpp
// FUNCTION: 0x00A0DBA0
bool FaceFXNode::contains(FaceFXNode* target) {
    FaceFXNode* node = this;
    while (node != 0) {
        if (node == target)
            return true;
        node = node->next;
    }
    return false;
}
