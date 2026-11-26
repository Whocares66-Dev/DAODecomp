#include "GFxResource.h"
#include "GFxStream.h"  // verified class header (tools/adopt.py)

float FUN_00915B20(float value);

struct Run {
    int unk0, unk4;
    float* unk8;
};
struct Info {
    Run run;
    int unkC;
    unsigned unk10;
    float unk14, unk18, unk1C, unk20;
    int unk24;
    char unk28;
};

struct Result;
struct ReleaseTable {
    void (__fastcall *unk0)(Result*, int);
    void (__fastcall *release)(Result*, int);
};
struct Result {
    int unk4;
    ReleaseTable* unk8;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3(Info*);
};
struct Interface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Result* v3(int);
};
struct Returned {
    int pad0[4];
    Interface iface;
};
class GFxEditTextCharacter {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual Returned* v16();
    class TextDocumentListener {
    public:
        bool FUN_009208F0(int, Info*);
    };
};

// Converts text dimensions from twips to pixels and forwards the event to the listener.

struct Ref { int pad[3]; int count; };
struct Callback;
struct VTable { void (__thiscall *call)(Callback*); };
struct Callback { int pad[2]; VTable* vtable; };
struct Object {
    int unk0; Ref* unk4; int unk8; Callback* unkC;
    Object(const Object& other);
};
// Copies the fields, retaining the referenced objects.

struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& r):value(r.value) {} };
struct ResourceEntry { int unk0; GFxResource* unk4; };
class ResourceTable { public: bool FUN_0091A880(ResourceEntry*, ResourceId); };
struct Loader { char pad0[0x1c]; char unk1C[0xc]; ResourceTable* unk28; char pad2c[4]; char unk30[0x2b4-0x30]; char pad2b4[0x310-0x2b4]; GFxStream* unk310; };
__forceinline ResourceTable* Prepare(Loader* l, ResourceEntry* e) { return l->unk28; }
__forceinline bool Lookup(Loader* l, ResourceEntry* e, ResourceId key) { return Prepare(l,e)->FUN_0091A880(e,key); }
extern const char* PTR_DAT_00B499E4[];
void __cdecl FUN_009105E0(char*, const char*, ...);
// Reads text rendering settings and marks a matching resource.

// From src/ThirdParty_Scaleform/0x009208F0_FUN_009208F0.cpp
// FUNCTION: 0x009208F0
bool GFxEditTextCharacter::TextDocumentListener::FUN_009208F0(int, Info* p)
{
    GFxEditTextCharacter* owner = (GFxEditTextCharacter*)((char*)this - 0xd4);
    Returned* returned = owner->v16();
    Interface* iface = (Interface*)((char*)returned + 16);
    Result* r = iface->v3(3);
    if (r) {
        Info copy;
        copy.unk18 = FUN_00915B20(p->unk18);
        copy.unk20 = FUN_00915B20(p->unk20);
        copy.unkC = p->unkC;
        copy.unk1C = FUN_00915B20(p->unk1C);
        Run run = p->run;
        unsigned count = p->unk10;
        copy.run.unk8 = run.unk8;
        copy.unk10 = count;
        copy.run.unk0 = run.unk0;
        copy.run.unk4 = run.unk4;
        copy.unk24 = p->unk24;
        copy.unk14 = FUN_00915B20(p->unk14);
        copy.unk28 = p->unk28;

        unsigned i = 0;
        if (count > 0) {
            do {
                float* v = &p->run.unk8[i];
                *v = FUN_00915B20(*v);
                ++i;
            } while (i < copy.unk10);
        }

        if (r->v3(&copy)) {
            p->unk24 = copy.unk24;
            p->unk28 = copy.unk28;
            r->unk8->release(r, 0);
            return true;
        }
        r->unk8->release(r, 0);
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00922DC0_FUN_00922DC0.cpp
// FUNCTION: 0x00922DC0
Object::Object(const Object& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    ++unk4->count;
    unk8 = other.unk8;
    Callback* p = other.unkC;
    if (p) p->vtable->call(p);
    unkC = other.unkC;
}

// From src/ThirdParty_Scaleform/0x00923DB0_FUN_00923DB0.cpp
// FUNCTION: 0x00923DB0
void __stdcall FUN_00923DB0(Loader* loader, int unused) {
 GFxStream* s=loader->unk310; if (!s) s=(GFxStream*)loader->unk30;
 unsigned short id=s->ReadU16();
 s=loader->unk310; if (!s) s=(GFxStream*)loader->unk30;
 volatile unsigned flag=s->ReadUInt(2); unsigned grid=s->ReadUInt(3);
 union { unsigned u; float f; } thickness, sharpness;
 thickness.f = s->ReadFloat(); sharpness.f = s->ReadFloat();
 if (s->IsVerboseParse()) {
  FUN_009105E0(loader->unk1C,"CSMTextSettings, id = %d\n",id);
  FUN_009105E0(loader->unk1C,"  FlagType = %s, GridFit = %s\n",(unsigned&)flag == 0 ? "System" : "Internal",PTR_DAT_00B499E4[grid]);
  FUN_009105E0(loader->unk1C,"  Thinkness = %f, Sharpnesss = %f\n",thickness.f,sharpness.f);
 }
 ResourceEntry entry={0,0};
 if (Lookup(loader,&entry,id)) {
  if (entry.unk0) return;
  GFxResource* resource=entry.unk4;
  if (!resource) return;
  if ((resource->GetResourceTypeCode() & 0xff00)==0x8300) *(unsigned short*)((char*)resource+0x50)|=0x400;
  else if ((resource->GetResourceTypeCode() & 0xff00)==0x8200) *((unsigned char*)resource+0x44)|=1;
 }
 if (!entry.unk0 && entry.unk4) entry.unk4->Release();
}
