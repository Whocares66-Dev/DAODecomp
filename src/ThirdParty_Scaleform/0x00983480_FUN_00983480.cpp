struct GASValue { void* unk0; void* unk4; unsigned char unk8; void FUN_00980E00(const GASValue*, unsigned char); };
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct Ref { int unk0; int unk4; struct Dispatch { void (__thiscall *unk0)(Ref*); }* unk8; int unkC; struct VTable { void* unk0; void* unk4; int (__thiscall *unk8)(void*); void* pad[11]; GASValue* (__thiscall *unk38)(void*, State*); }* unk10; };
#pragma pack(push, 4)
struct Value { unsigned char unk0; union { unsigned char b; double d; int i; Ref* p; GASValue value; } unk4; };
#pragma pack(pop)
void __fastcall FUN_00983360(Value*);
// Copies a tagged value and retains any referenced objects.
// FUNCTION: 0x00983480
void __fastcall FUN_00983480(Value* self, void*, const Value* src) {
 if (self->unk0 >= 5) FUN_00983360(self);
 self->unk0 = src->unk0;
 switch (src->unk0) {
 case 2: self->unk4.b = src->unk4.b; return;
 
 
 case 5: case 11: self->unk4.p = src->unk4.p; ++self->unk4.p->unkC; return;
 case 3: self->unk4.d = src->unk4.d; return;
 case 4: self->unk4.i = src->unk4.i; return;
 case 6: {
  Ref* ptr = src->unk4.p; if (ptr) {
  if (ptr->unk10->unk8(&ptr->unk10) == 0x17) {
   self->unk0 = 8;
   State state;
   self->unk4.value.FUN_00980E00(src->unk4.p->unk10->unk38(&src->unk4.p->unk10, &state), 0);
   FUN_00980BF0(&state);
   return;
  }
 } else { self->unk4.p = 0; return; } goto object_case; }

 case 7: self->unk4.p = src->unk4.p; if (self->unk4.p) ++self->unk4.p->unk0; return;
 case 8: case 12: self->unk4.value.FUN_00980E00(&src->unk4.value, 0); return;
 case 9: object_case: self->unk4.p = src->unk4.p; self->unk4.p->unk8->unk0(self->unk4.p); return;
 }
}




