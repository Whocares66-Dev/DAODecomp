
#pragma pack(push,4)
struct State { int a,b,c; };
void __fastcall FUN_00980BF0(State*);
struct GASValue { int a,b,c; void FUN_00980E00(const GASValue*, unsigned char); };
struct Ref { char pad[12]; int refs; };
struct Count { int refs; };
struct Interface { virtual void f0(); virtual void f1(); virtual int f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual GASValue* f14(State*); };
struct Object { char pad[8]; Interface* other; int padC; Interface iface; };
struct Value { unsigned char type; char pad[3]; union { unsigned char byteValue; double number; int integer; Ref* ref; Object* object; Count* count; GASValue payload; }; };
#pragma pack(pop)
// Copies a tagged value and retains or converts its payload.

struct RefThingCtor {
    unsigned char tag;
    unsigned char pad1, pad2, pad3;
    int unk4;
    int FUN_00982CA0(int param);
    int FUN_00983120(int param);
    int FUN_00983240(int param);
};
// Forwards to the appropriate value helper based on the tag and adjusts its result.

// From src/ThirdParty_Scaleform/0x00982A50_FUN_00982A50.cpp
// FUNCTION: 0x00982A50
Value* __fastcall FUN_00982A50(Value* self, void*, const Value* src) {
 self->type=src->type;
 switch(src->type) {
 case 2: self->byteValue=src->byteValue; break;
 case 5: case 11: self->ref=src->ref; ++self->ref->refs; break;
 case 3: self->number=src->number; break;
 case 4: self->integer=src->integer; break;
 case 6: {
  Object* obj = src->object;
  if (obj) {
   if (obj->iface.f2()==0x17) {
    self->type=8; State state; self->payload.FUN_00980E00(src->object->iface.f14(&state),0); FUN_00980BF0(&state); break;
   }
  } else { self->object=0; break; }
 goto copy_object; }
 case 7: self->count=src->count; if(self->count) ++self->count->refs; break;
 case 8: case 12: self->payload.FUN_00980E00(&src->payload,0); break;
 case 9: copy_object: self->object=src->object; (*(void (__thiscall **)(Object*))self->object->other)(self->object); break;
 }
 return self;
}

// From src/ThirdParty_Scaleform/0x00983240_FUN_00983240.cpp
// FUNCTION: 0x00983240
int RefThingCtor::FUN_00983240(int param)
{
    if (tag == 7) {
        int result = FUN_00982CA0(param);
        if (result != 0)
            return result + 0x6c;
    } else {
        int result = FUN_00983120(param);
        if (result != 0)
            return result + 0x10;
    }
    return 0;
}
