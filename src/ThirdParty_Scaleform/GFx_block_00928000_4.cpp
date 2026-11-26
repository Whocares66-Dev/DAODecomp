#include <intrin.h>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"

#pragma intrinsic(_WriteBarrier)

struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef* FUN_009AE590(GASFunctionRef*, GASGlobalContext*);

struct GASStringNode {
    int unk0[3];
    int refs;
    unsigned hash;
};
struct GASString { GASStringNode* node; };

typedef GASFunctionRef* (*Factory)(GASFunctionRef*, GASGlobalContext*);
struct Binding { Factory create; GASObjectInterface::Data* owner; };
struct Pair { const GASString* key; const Binding* binding; };
union Local { Pair pair; GASValue value; };

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct FactoryTable { void FUN_00927C90(const Pair&, unsigned); };
// Registers the StyleSheet factory and sets the class-name value on the package object.

struct Log;
struct Value { unsigned char type; char pad[3]; unsigned char data; void FUN_00983360(); void* FUN_00983120(Log*); };
struct TypeObject { virtual void f0(); virtual void f1(); virtual int getType(); };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; Log* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
struct Owner { char pad[0x14e]; unsigned char flags; void FUN_009287C0(); };
struct Interface;
struct ScaleformThing { virtual void f0(); virtual void f1(); virtual const char*** getName(); char pad[0x98]; Owner* owner; void FUN_00929080(Args*, int, Value*); };
void __fastcall FUN_00928AA0(ScaleformThing*);
void FUN_00922C50(Interface*, const char*, const char*);
struct ArrayObject { char pad[0x10]; TypeObject type; char pad14[0x20]; Value** values; int count; };
class GASTextFieldProto { public: static void setImageSubstitutions(Args*); };

struct Data { int refs; char flag; };
struct Object;
struct ObjectVTable { void (__fastcall *first)(Object*); void (__fastcall *second)(Object*, int); };
struct Object { int unk0, unk4; ObjectVTable* table; };
class GASTextFieldObject {
public:
    char pad0[0x30];
    Data* unk30;
    Object* unk34;
    int FUN_00929820();
};
// Clears unused data and invokes the object's callbacks.

struct FUN_0092AA30_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA30(char value);
};

// Sets or clears flag bit 8 at offset 0xC4.

struct FUN_0092AA50_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA50(char value);
};

// Sets or clears flag bit 9 at offset 0xC4.

struct FUN_0092AA70_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA70(char value);
};

// Sets or clears flag bit 10 at offset 0xC4.

struct FUN_0092AA90_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA90(char value);
};

// Sets or clears flag bit 11 at offset 0xC4.

extern char DAT_00adff52;

class GFxEditTextCharacter {
public:
    char* vfunction2(int arg);
};

class GMatrix2D { public: void SetIdentity(); void FUN_0097B040(GMatrix2D*); GMatrix2D* FUN_0092AB10(GMatrix2D*); };
// Forwards matrix setup to GMatrix2D and a helper.

struct ScaleformData {
    char pad0[0x137];
    unsigned char unk137;
    char pad138[8];
    unsigned int unk140;
    void SetPackedValue(unsigned int value);
};

// From src/ThirdParty_Scaleform/0x00928B10_FUN_00928B10.cpp
// FUNCTION: 0x00928B10
void __fastcall FUN_00928B10(GASGlobalContext* context, void*, GASStringContext* sc, GASObject* package) {
    const GASString* name = reinterpret_cast<const GASString*>(&context->pad14[0x94 - 0x14]);
    Local temp;
    Binding binding;
    binding.create = FUN_009AE590;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString*>(&context->pad14[0x94 - 0x14]);
    const GASString* __restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable*>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner) {
        GASObjectInterface::Data* owner = binding.owner;
        owner->unk8->release(owner, 0);
    }

    temp.value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    temp.value.type = 11;
    ++reinterpret_cast<GASStringNode*>(temp.value.data0)->refs;
    typedef void (__thiscall *SetMember)(GASObjectInterface*, GASStringContext*, const GASString*, const GASValue*, char*);
    GASObjectInterface* object = reinterpret_cast<GASObjectInterface*>(reinterpret_cast<char*>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember**>(object))[12](object, sc, name, &temp.value, &flags);
    if (temp.value.type >= 5)
        temp.value.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009296A0_GASTextFieldProto_setImageSubstitutions.cpp
// FUNCTION: 0x009296A0
void GASTextFieldProto::setImageSubstitutions(Args* args) {
 Value* result = args->result;
 result->FUN_00983360(); result->type = 2; result->data = 0;
 if (args->object && args->object->getType() == 4) {
  ScaleformThing* field = args->object ? (ScaleformThing*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   if (((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->type == 1) {
    FUN_00928AA0(field); field->owner->FUN_009287C0(); field->owner->flags |= 2; return;
   }
   ArrayObject* obj = (ArrayObject*)((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983120(args->env);
   if (obj) {
    if (obj->type.getType() == 7) {
     int count = obj->count;
     for (int i = 0; i < count; ++i) field->FUN_00929080(args, i, obj->values[i]);
    } else field->FUN_00929080(args, 0, ((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0));
   } else FUN_00922C50((Interface*)((char*)field + 0x10), "%s.setImageSubstitutions() failed: parameter should be either 'null', object or array\n", **field->getName());
  }
 }
}

// From src/ThirdParty_Scaleform/0x00929820_FUN_00929820.cpp
// FUNCTION: 0x00929820
int GASTextFieldObject::FUN_00929820() {
    if (unk34 && !unk30->flag) {
        Data* data = unk30;
        if (data && --data->refs == 0) GMemory::Free(data);
        unk30 = 0;
        unk34 = 0;
    }
    Object* p = unk34;
    if (p) {
        p->table->first(p);
        p->table->first(p);
        p->table->second(p, 0);
        p->table->second(p, 0);
    }
    return (int)p;
}

// From src/ThirdParty_Scaleform/0x0092A800_FUN_0092A800.cpp
// FUNCTION: 0x0092A800
float __fastcall FUN_0092A760(unsigned char* param_1)
{
    return param_1[0x136] * 0.0625;
}

// From src/ThirdParty_Scaleform/0x0092AA30_FUN_0092AA30.cpp
// FUNCTION: 0x0092AA30
void FUN_0092AA30_Target::FUN_0092AA30(char value)
{
    if (value)
        flags |= 0x100;
    else
        flags &= 0xfeff;
}

// From src/ThirdParty_Scaleform/0x0092AA50_FUN_0092AA50.cpp
// FUNCTION: 0x0092AA50
void FUN_0092AA50_Target::FUN_0092AA50(char value)
{
    if (value)
        flags |= 0x200;
    else
        flags &= 0xfdff;
}

// From src/ThirdParty_Scaleform/0x0092AA70_FUN_0092AA70.cpp
// FUNCTION: 0x0092AA70
void FUN_0092AA70_Target::FUN_0092AA70(char value)
{
    if (value)
        flags |= 0x400;
    else
        flags &= 0xfbff;
}

// From src/ThirdParty_Scaleform/0x0092AA90_FUN_0092AA90.cpp
// FUNCTION: 0x0092AA90
void FUN_0092AA90_Target::FUN_0092AA90(char value)
{
    if (value)
        flags |= 0x800;
    else
        flags &= 0xf7ff;
}

// From src/ThirdParty_Scaleform/0x0092AAB0_FUN_0092AAB0.cpp
// FUNCTION: 0x0092AAB0
char* GFxEditTextCharacter::vfunction2(int arg)
{
    return &DAT_00adff52;
}

// From src/ThirdParty_Scaleform/0x0092AAD0_FUN_0092AAD0.cpp
// FUNCTION: 0x0092AAD0
unsigned int FUN_0092AAD0(unsigned int value)
{
    return value / 20;
}

// From src/ThirdParty_Scaleform/0x0092AB10_FUN_0092AB10.cpp
// FUNCTION: 0x0092AB10
GMatrix2D* GMatrix2D::FUN_0092AB10(GMatrix2D* matrix) {
    matrix->SetIdentity();
    FUN_0097B040(matrix);
    return matrix;
}

// From src/ThirdParty_Scaleform/0x0092AB30_FUN_0092AB30.cpp
// FUNCTION: 0x0092AB30
void ScaleformData::SetPackedValue(unsigned int value) {
    unk140 = (static_cast<unsigned int>(unk137) << 24) | (value & 0x00ffffff);
}
