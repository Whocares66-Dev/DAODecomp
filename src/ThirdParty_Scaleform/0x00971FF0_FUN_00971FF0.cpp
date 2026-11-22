struct Object { int unk0, unk4, unk8; };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };
struct GASValue {
 Object* unk0; Object* unk4; unsigned char unk8;
 void FUN_00980E00(const GASValue*, unsigned char);
 void FUN_00983ED0(const GASValue*);
};
struct FUN_00980C80_owner { Object* unk0; Object* unk4; unsigned char unk8; void FUN_00980E50(const FUN_00980C80_owner&); };
struct Value { unsigned char type; unsigned char flags; short pad; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_009808A0(int*);
void __fastcall FUN_00980BF0(State*);
struct Ref { int unk0, unk4, unk8, unkC; struct VTable { int unk0[13]; bool (__thiscall *unk34)(void*, int*, int*, GASValue*); }* unk10; };
struct GASObject;
struct GASButtonObject;
struct GASEnvironment;
struct GASObject {
 int unk0;
 Ref* parent;
 int pad8[8];
 GASValue unk28;
 GASValue unk34;
 bool vfunction14(int*, int*, GASValue*);
 bool vfunction8(int*, int*, Value*);
};
template<class T, class U> struct GASPrototype : GASObject { bool FUN_00971FF0(int*, int*, GASValue*); };

// Looks up special prototype members, or forwards to the base object.
// FUNCTION: 0x00971FF0
template<> bool GASPrototype<GASButtonObject,GASEnvironment>::FUN_00971FF0(int* env, int* name, GASValue* result)
{
 int* p = (int*)(*env + 0x128);
 bool first;
 if (*((unsigned char*)env+4) > 6) first = *p == *name;
 else {
   if (!((int*)*name)[2]) FUN_009808A0((int*)*name);
   first = ((int*)*p)[2] == ((int*)*name)[2];
 }
 if (!first) {
   p = (int*)(*env + 0x124);
   bool second;
   if (*((unsigned char*)env+4) > 6) second = *p == *name;
   else {
     if (!((int*)*name)[2]) FUN_009808A0((int*)*name);
     second = ((int*)*p)[2] == ((int*)*name)[2];
   }
   if (!second) return GASObject::vfunction14(env,name,result);
 }
 Value value;
 Value temp; temp.type = 0; temp.flags = 0;
 value.type = 10;
 if (GASObject::vfunction8(env,name,&temp)) value.FUN_00983480(&temp);
 if (value.type != 10) ((Value*)result)->FUN_00983480(&value);
 else {
   GASValue local;
   local.FUN_00980E00(&unk28,0);
   if (first) ((FUN_00980C80_owner*)&local)->FUN_00980E50(*(FUN_00980C80_owner*)&unk34);
   else {
     GASValue other;
     other.FUN_00980E00(&unk28,0);
     ((FUN_00980C80_owner*)&local)->FUN_00980E50(*(FUN_00980C80_owner*)&other);
     FUN_00980BF0((State*)&other);
   }
   if (!local.unk0) {
    Ref* owner = parent;
    if (owner) {
     bool ret = owner->unk10->unk34(&owner->unk10,env,name,result);
     FUN_00980BF0((State*)&local);
     if (value.type >= 5) value.FUN_00983360();
     if (temp.type >= 5) temp.FUN_00983360();
     return ret;
    }
   }
   result->FUN_00983ED0(&local);
   FUN_00980BF0((State*)&local);
 }
 if (value.type >= 5) value.FUN_00983360();
 if (temp.type >= 5) temp.FUN_00983360();
 return true;
}
