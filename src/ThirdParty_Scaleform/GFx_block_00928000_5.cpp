#include <intrin.h>
#include <stddef.h>
#include <new>

typedef unsigned (__thiscall *GetFlags)(void*);
typedef void* (__thiscall *GetObject)(void*);
typedef void* (__thiscall *FindObject)(void*, int);
typedef void (__fastcall *ReleaseObject)(void*, int);

#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void __stdcall Free(void*); }
namespace GUTF8Util { int __stdcall GetLength(const char*,int); void __stdcall DecodeString(unsigned short*,const char*,int); }
struct StackBuf { unsigned short* ptr; unsigned capacity; unsigned short buf[512]; };
struct WideBuf { unsigned short* data; unsigned length; unsigned short* inlineBuf; unsigned capacity; bool Resize(unsigned); void Clear(); void Trim(); };
struct GArrayData { void* data; unsigned size, capacity; void FUN_00925160(unsigned); };
struct ScaleformUnknown { char pad[0x28]; unsigned char flags; int FUN_009884B0(); void FUN_00988540(WideBuf*); };
struct ScaleformObject { char pad[0x64]; union { unsigned char flags; struct { unsigned char selected:1; }; }; unsigned GetDword_0x20(); void FUN_00999880(unsigned,bool); };
struct Object { char pad[0x10]; ScaleformUnknown* text; char pad14[0x108]; ScaleformObject* selection; void FUN_00990D60(const char*,int); void FUN_00990D90(unsigned short*,int); void FUN_00990E60(const char*,int,char,GArrayData*,void*); void FUN_00990ED0(unsigned short*,int,char,GArrayData*,void*); };
struct TextString { char pad[12]; char text[1]; };
struct StringRef { TextString* ptr; void FUN_0090F6E0(const char*); };
struct TextData { char pad[0x30]; };
struct TextDataRef { TextData* ptr; };
__forceinline void* GetStyle(TextDataRef* r) { TextData* p = r ? r->ptr : 0; return p ? (char*)p+0x30 : 0; }
struct Translator; struct ReleaseVtable { void* unused; void (__fastcall *release)(Translator*, int); };
struct Translator { int unk4; ReleaseVtable* release; virtual void v0(); virtual unsigned flags(); virtual bool translate(WideBuf*,const unsigned short*); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); };
struct TranslationState { virtual void v0(); virtual void v1(); virtual void v2(); virtual Translator* get(int); };
struct Movie { char pad[0x10]; TranslationState state; void FUN_00927440(); };
struct GFxEditTextCharacter { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual Movie* movie(); char pad[0x98]; Object* obj; char padA0[0x24]; union { unsigned short flags; struct { unsigned short bit0:3, disabled:1, html:1, rest:11; }; }; char padC6[2]; StringRef str; TextDataRef* data; void FUN_009267E0(); void FUN_00923710(GArrayData*); void FUN_009287F0(); void FUN_00928BB0(const char*,bool); };
void __fastcall FUN_009267E0(GFxEditTextCharacter*,void*) throw();
extern unsigned short DAT_00ADEF14;
// Updates text, optionally translating and parsing markup.

struct GASTextFieldObject {
    int pad0;
    unsigned int unk4;
    unsigned int unk8;
    GASTextFieldObject(int) throw();
};
struct GASTextFieldCtorFunction {
    GASTextFieldObject* vfunction13(int);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }

struct FUN_0092AB50_Data {
    unsigned short pad0[0x14a / 2];
    unsigned short value;
};
void FUN_00915B20(float param_1);

// Reads a 16-bit field at +0x14a, converts it to float, and forwards it.

struct FUN_0092AB70_Data {
    unsigned char pad00[0x10];
    unsigned char byte10;
    unsigned char byte11;
    unsigned char byte12;
    unsigned char byte13;
    unsigned char byte14;
    unsigned char byte15;
    unsigned char byte16;
    unsigned char byte17;
    unsigned short word18;
    unsigned short word1A;
    unsigned short word1C;
    unsigned short word1E;
    unsigned int dword20;
};

struct FUN_0092AB70_Object {
    unsigned char pad00[0x10];
    unsigned char byte10;
    unsigned char byte11;
    unsigned char byte12;
    unsigned char byte13;
    unsigned char byte14;
    unsigned char byte15;
    unsigned char byte16;
    unsigned char byte17;
    unsigned short word18;
    unsigned short word1A;
    unsigned short word1C;
    unsigned short word1E;
    unsigned int dword20;
    FUN_0092AB70_Object& Copy(const FUN_0092AB70_Data& other);
};

// Copies the fixed-size payload beginning at offset 0x10.

struct ChildA {
    unsigned char pad0[0x64];
    unsigned char flags;
};

struct StateA {
    unsigned char pad0[0x11c];
    ChildA* child;
};

struct StateB {
    int pad0[0x50 / 4];
    unsigned char flags;
};

struct Root {
    int pad0[0x98 / 4];
    StateB* stateB;
    StateA* stateA;
    unsigned char FUN_0092ABE0();
};

// Returns the active-state bit, falling back to the secondary state.

struct ScaleformObj { char pad[0x14d]; unsigned char flags; void FUN_00990B50(); };
void __fastcall FUN_00990B30(unsigned char*);
struct S { char pad[0x9c]; ScaleformObj* obj; char pad2[0x24]; unsigned short flags; };
// Updates flags on the associated Scaleform object.

struct Dims { char pad[0x24]; unsigned int a; unsigned int b; };
struct Node {
    char pad0[0x10]; Dims* dims; char pad1[0x50]; unsigned char flags;
    __forceinline unsigned char Bit0() const { return flags & 1; }
    __forceinline unsigned char Bit1() const { return (flags >> 1) & 1; }
};
struct Info {
    char pad[0x50]; unsigned char flags;
    __forceinline unsigned char Bit3() const { return (flags >> 3) & 1; }
    __forceinline unsigned char Bit5() const { return (flags >> 5) & 1; }
};
struct Owner { char pad[0x11c]; Node* node; };
struct Obj {
    char pad[0x98];
    Info* info;
    Owner* owner;
    // Returns the larger of two extents of the node, or 0 when it is not usable.
    unsigned int Get();
};

struct ScaleformValue {
    int FUN_00983C00(int*);
};

struct ScaleformThing {
    char pad0[0x64];
    volatile unsigned char flags;

    __forceinline bool Flag0() const {
        union { unsigned char bits; bool value; } flag;
        flag.bits = flags & 1;
        return flag.value;
    }

    __forceinline bool Flag1() const {
        union { unsigned char bits; bool value; } flag;
        flag.bits = (flags >> 1) & 1;
        return flag.value;
    }

    bool FUN_00998910(int, unsigned char*);
    void FUN_00999F50(unsigned);
    void FUN_0099A2D0(int, unsigned char*);
};

struct State {
    char pad0[8];
    char* unk8;
    char padC[12];
    int* unk18;

    ScaleformValue* FUN_00983430(unsigned);
};

struct ScaleformContext {
    char pad0[0x11c];
    ScaleformThing* unk11C;
};

struct ScaleformOwner {
    char pad0[0x9c];
    ScaleformContext* unk9C;
};

static __forceinline void DispatchOne(ScaleformOwner* owner, int value, unsigned char flags) {
    owner->unk9C->unk11C->FUN_00998910(value & 0xffff, &flags);
}

// Dispatches the first argument's action code using the ID and flags packed in the second argument.

struct GFxThing { char pad[0x130]; unsigned char unk130; void Set(float value); };

class GFxColorTransform {
public:
    char pad0[0x134];
    unsigned char unk134;
    void Set(float value);
};

typedef struct {
    char pad[0x137];
    unsigned char unk137;
    char pad138[11];
    unsigned char unk143;
    void FUN_0092B740(float value);
} Object0092B740;
// Clamps a scaled value and stores it in two bytes.

// From src/ThirdParty_Scaleform/0x00928BB0_FUN_00928BB0.cpp
// FUNCTION: 0x00928BB0
void GFxEditTextCharacter::FUN_00928BB0(const char* text, bool markup) {
 if (data && data->ptr) markup=true;
 str.FUN_0090F6E0(text);
 if (markup) flags |= 0x1000; else flags &= ~0x1000;
 const char* utf8 = str.ptr->text;
 bool changed=false;
 if ((unsigned char)disabled == 0) {
  TranslationState* state=&movie()->state; Translator* tr=state->get(3);
  if (tr) {
   StackBuf a, b; a.ptr=a.buf; a.capacity=512; b.ptr=b.buf; b.capacity=512;
   WideBuf out={a.ptr,0,a.ptr,a.capacity}, in={b.ptr,0,b.ptr,b.capacity};
   bool ok;
   if (markup && !(tr->flags() & 1)) {
    FUN_009267E0();
    obj->FUN_00990E60(utf8,-1,html,0,GetStyle(data));
    WideBuf tmp={0,0,0,0};
    obj->text->FUN_00988540(&tmp);
    if ((unsigned char)(tr->flags() >> 2) & 1) tmp.Trim();
    ok=tr->translate(&out,tmp.data ? tmp.data : &DAT_00ADEF14);
    tmp.Clear();
   } else {
    in.Resize(GUTF8Util::GetLength(utf8,-1)+1);
    GUTF8Util::DecodeString(in.data,utf8,-1);
    ok=tr->translate(&out,in.data ? in.data : &DAT_00ADEF14);
   }
   if (ok) {
    if ((unsigned char)(tr->flags() >> 1) & 1) {
     FUN_009267E0();
     GArrayData arr={0,0,0};
     void* style=GetStyle(data);
     obj->FUN_00990ED0(out.data ? out.data : &DAT_00ADEF14,-1,html,&arr,style);
     if (arr.size > 0) FUN_00923710(&arr);
     arr.FUN_00925160(0); if (arr.data) GMemory::Free(arr.data);
    } else obj->FUN_00990D90(out.data ? out.data : &DAT_00ADEF14,-1);
    changed=true;
   }
   in.Clear(); out.Clear(); tr->release->release(tr,0);
   if (ok) goto done;
  }
 }
 if (markup) {
  FUN_009267E0();
  GArrayData arr={0,0,0};
  obj->FUN_00990E60(utf8,-1,html,&arr,GetStyle(data));
  if (arr.size > 0) FUN_00923710(&arr);
  arr.FUN_00925160(0); if (arr.data) GMemory::Free(arr.data);
 } else obj->FUN_00990D60(utf8,-1);
 done:
 Object* current=obj;
 if (current->selection) { unsigned char f = current->selection->flags & 1; _ReadWriteBarrier(); if (f) goto afterSelection;
  unsigned n=current->text->FUN_009884B0();
  ScaleformObject* selection=obj->selection;
  if (selection->GetDword_0x20()>n) obj->selection->FUN_00999880(n,false);
 }
 afterSelection:
 if (data && data->ptr && (obj->text->flags & 1)) FUN_009287F0();
 if (changed) ((Movie*)this)->FUN_00927440();
 flags |= 0x2000;
}

// From src/ThirdParty_Scaleform/0x00929B40_FUN_00929B40.cpp
// FUNCTION: 0x00929B40
GASTextFieldObject* GASTextFieldCtorFunction::vfunction13(int arg) {
    GASTextFieldObject* p = (GASTextFieldObject*)GMemory::Alloc(0x3c);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASTextFieldObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0092AB50_FUN_0092AB50.cpp
// FUNCTION: 0x0092AB50
void __fastcall FUN_0092AB50(FUN_0092AB50_Data* param_1) {
    FUN_00915B20((float)param_1->value);
}

// From src/ThirdParty_Scaleform/0x0092AB70_FUN_0092AB70.cpp
// FUNCTION: 0x0092AB70
FUN_0092AB70_Object& FUN_0092AB70_Object::Copy(const FUN_0092AB70_Data& other) {
    byte10 = other.byte10;
    byte11 = other.byte11;
    byte12 = other.byte12;
    byte13 = other.byte13;
    byte14 = other.byte14;
    byte15 = other.byte15;
    byte16 = other.byte16;
    byte17 = other.byte17;
    word18 = other.word18;
    word1A = other.word1A;
    word1C = other.word1C;
    word1E = other.word1E;
    dword20 = other.dword20;
    return *this;
}

// From src/ThirdParty_Scaleform/0x0092ABE0_FUN_0092ABE0.cpp
// FUNCTION: 0x0092ABE0
unsigned char Root::FUN_0092ABE0() {
    StateA* a = stateA;
    ChildA* child = a->child;
    int value = (int)child;
    if (value != 0) {
        unsigned char result = child->flags;
        result >>= 1;
        result &= 1;
        return result;
    }
    unsigned char result = stateB->flags;
    result >>= 5;
    result &= 1;
    return result;
}

// From src/ThirdParty_Scaleform/0x0092AC10_FUN_0092AC10.cpp
// FUNCTION: 0x0092AC10
void __fastcall FUN_0092AC10(unsigned char* p)
{
    void* owner = p - 0xd4;
    void* parent = ((GetObject)(*(void***)owner)[16])(owner);
    void* iface = (char*)parent + 0x10;
    void* object = ((FindObject)(*(void***)iface)[3])(iface, 3);
    union { unsigned value; struct { unsigned : 3; unsigned flag : 1; }; } flags;
    if (object && ((flags.value = ((GetFlags)(*(void***)object)[1])(object)), flags.flag ? true : false))
        p[0x10] |= 1;
    else
        p[0x10] &= ~1;
    if (object)
        ((ReleaseObject)(*(void***)( (char*)object + 8))[1])(object, 0);
}

// From src/ThirdParty_Scaleform/0x0092AC80_FUN_0092AC80.cpp
// FUNCTION: 0x0092AC80
void __fastcall FUN_0092AC80(S* p) {
 unsigned char b = p->flags & 1;
 bool active = b && (!(p->obj->flags & 8) || !(p->obj->flags & 4));
 _ReadWriteBarrier();
 if (active) FUN_00990B30((unsigned char*)p->obj); else p->obj->flags &= 0xfe;
 if (b) p->obj->FUN_00990B50(); else p->obj->flags &= 0xfd;
 p->flags |= 0x2000;
}

// From src/ThirdParty_Scaleform/0x0092B220_FUN_0092B220.cpp
// FUNCTION: 0x0092B220
unsigned int Obj::Get()
{
    Node* n = owner->node;
    unsigned char a = n ? n->Bit0() : info->Bit3();
    if (!a || (n ? n->Bit1() : info->Bit5())) {
        if (n) {
            unsigned int x = n->dims->b;
            unsigned int y = n->dims->a;
            if (x < y)
                return y;
            return x;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0092B280_FUN_0092B280.cpp
// FUNCTION: 0x0092B280
void FUN_0092B280(State* state) {
    State* s = state;
    ScaleformOwner* owner = s->unk8 ? (ScaleformOwner*)(s->unk8 - 0x6c) : 0;
    ScaleformThing* thing = owner->unk9C->unk11C;
    if (thing && (!thing->Flag0() || thing->Flag1())) {
        int action = s->FUN_00983430(0)->FUN_00983C00(s->unk18);
        switch (action) {
        case 0: {
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            unsigned char flags = (value >> 16) | 0x80;
            owner->unk9C->unk11C->FUN_0099A2D0(value & 0xffff, &flags);
            break;
        }
        case 1: {
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            DispatchOne(owner, value, (value >> 16) | 0x80);
            break;
        }
        case 2: {
            ScaleformThing* target = owner->unk9C->unk11C;
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            target->FUN_00999F50((unsigned short)value);
            break;
        }
        }
    }
}

// From src/ThirdParty_Scaleform/0x0092B560_FUN_0092B560.cpp
// FUNCTION: 0x0092B560
// Scales a float by 16, rounds it down after adding 0.5, clamps to 255, and stores one byte at +0x130.
void GFxThing::Set(float value) {
    unsigned long rounded = (unsigned long)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk130 = (unsigned char)rounded;
}

// From src/ThirdParty_Scaleform/0x0092B650_FUN_0092B650.cpp
// FUNCTION: 0x0092B650
void GFxColorTransform::Set(float value) {
    unsigned rounded = (unsigned)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk134 = (unsigned char)rounded;
}

// From src/ThirdParty_Scaleform/0x0092B740_FUN_0092B740.cpp
// FUNCTION: 0x0092B740
void Object0092B740::FUN_0092B740(float value) {
    value = value * 255.0;
    float capped = value < 255.0 ? value : 255.0f;
    value = capped < 0.0 ? 0.0f : capped;
    unsigned char result = (unsigned char)(int)value;
    unk137 = result;
    unk143 = result;
}
