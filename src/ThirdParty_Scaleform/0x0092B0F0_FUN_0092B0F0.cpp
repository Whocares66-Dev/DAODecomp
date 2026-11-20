class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void* vfunction17();
 char pad[0x98];
 struct { char pad[0x11c]; struct { char pad[0x10]; struct { void FUN_00994170(int, int); } *unk10; void FUN_0099A9D0(int, int); } *unk11C; } *unk9C;
 void FUN_00920760();
 void FUN_0092B0F0(int, int);
};
// Updates selection and marks the associated state dirty.
// FUNCTION: 0x0092B0F0
void GFxEditTextCharacter::FUN_0092B0F0(int a, int b) {
 if (!unk9C->unk11C) FUN_00920760();
 if (unk9C->unk11C) {
  if (a == -1 || b == -1) unk9C->unk11C->unk10->FUN_00994170(0, 0);
  else unk9C->unk11C->FUN_0099A9D0(a, b);
  char* state = (char*)vfunction17();
  if (state) state[0x9ca] = 1;
 }
}

