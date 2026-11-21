struct Node { char* text; int unk4; int hash; int unkC; unsigned unk10:31; unsigned flags:1; __forceinline bool active() { return flags ? true : false; } };
struct Key { Node* symbol; };
struct LookupData { int FUN_0094E080(int); };
struct Item;
struct Arg; struct Item; struct Collection { Item* FUN_009DACB0(Arg**, Key*); };
struct Arg { char pad0[0xb0]; Node* unkB0; Node* unkB4; char padB8[0x28]; Node* unkE0; char padE4[8]; Node* unkEC; Node* unkF0; };
unsigned __fastcall FUN_0097B170(void*);
void __fastcall FUN_009808A0(Node*);
long __cdecl FUN_0094D430(char*, char**, bool);

__forceinline char* GetText(Node* n) { return n->text; }
struct GFxSprite {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void* f21();
 char pad4[0x20]; void* unk24; char pad28[0x74]; LookupData* unk9C; char padA0[4]; Collection unkA4; char padA5[0x97]; Arg* unk13C;
 void* FUN_00965190(Key*, bool);
};
// Resolves a symbol against sprite special names and its member collection.
// FUNCTION: 0x00965190
void* GFxSprite::FUN_00965190(Key* key, bool allowIndex) {
 bool sensitive = FUN_0097B170(this) > 6;
 Node* sym = key->symbol;
 if (sym->active()) {
  if (sensitive) {
   if (unk13C->unkB0 == sym || unk13C->unkE0 == sym) return this;
   if (unk13C->unkB4 == sym || unk13C->unkF0 == sym) return unk24;
   if (unk13C->unkEC == sym) return f21();
  } else {
   if (!sym->hash) FUN_009808A0(sym);
   Arg* context = unk13C;
   sym = key->symbol;
   if (context->unkB0 == sym || context->unkE0->hash == sym->hash) return this;
   if (context->unkB4 == sym || context->unkF0->hash == sym->hash) return unk24;
   if (context->unkEC->hash == sym->hash) return f21();
  }
 }
 char* text = GetText(key->symbol);
 if (*text == '_' && allowIndex) {
  char* end = 0;
  long index = FUN_0094D430(GetText(sym), &end, sensitive);
  if (index != -1 && !*end) return (void*)unk9C->FUN_0094E080(index);
 }
 return unkA4.FUN_009DACB0(&unk13C, key);
}





