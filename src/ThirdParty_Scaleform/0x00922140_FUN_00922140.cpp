struct GFxEditTextCharacter;
struct Handler;
struct HandlerVtable { void (__fastcall *acquire)(Handler*); void (__fastcall *release)(Handler*, int); };
struct Handler { int unk0, unk4; HandlerVtable* unk8; void FUN_00998DD0(void*, unsigned); };
struct Data2 { char pad0[0x1c]; Handler* unk1C; };
struct Data1 { char pad0[0x11c]; Data2* unk11C; };
struct Target { char pad0[0x9ca]; char unk9CA; };
struct GFxEditTextCharacter {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Target* vfunction17();
 char pad4[0x98]; Data1* unk9C;
 void FUN_00922140(void*, unsigned);
};
// Updates the handler and marks the associated target dirty.
// FUNCTION: 0x00922140
void GFxEditTextCharacter::FUN_00922140(void* a, unsigned b) {
 Data2* data = unk9C->unk11C;
 if (data) {
  Handler* h = data->unk1C;
  if (h) {
   h->unk8->acquire(h);
   h->FUN_00998DD0(a,b);
   Target* target = vfunction17();
   if (target) target->unk9CA = 1;
   h->unk8->release(h,0);
  }
 }
}
