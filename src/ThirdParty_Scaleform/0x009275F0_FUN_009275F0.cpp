struct ScaleformUnknown { int FUN_00985120(); int FUN_009884B0(); void FUN_0098CD20(const wchar_t*, int, unsigned, int, int, int); };
struct Owner;
struct OwnerVtable { void (__thiscall *add)(Owner*); void (__fastcall *release)(Owner*, int); };
struct Owner { char pad0[8]; OwnerVtable* vtable; char padC[4]; int unk10; char pad14[8]; ScaleformUnknown unk1C; char pad20[24]; int unk38; void FUN_00998DD0(const wchar_t*, int); void FUN_00998E30(unsigned); };
struct Controller { char pad0[0x1c]; Owner* unk1C; void FUN_00999880(unsigned, char); };
struct TextData { char pad0[0x10]; ScaleformUnknown* unk10; char pad14[0xfc]; unsigned unk110; char pad114[8]; Controller* unk11C; };
struct GFxEditTextCharacter { char pad0[0x9c]; TextData* unk9C; void FUN_00927440(); void FUN_009275F0(const wchar_t*, int); };
int __cdecl FUN_0091F8A0(const wchar_t*);

extern const wchar_t DAT_00ADEF14[];
// Inserts text into the edit text character and updates its selection.
// FUNCTION: 0x009275F0
void GFxEditTextCharacter::FUN_009275F0(const wchar_t* text, int count) {
 if (unk9C->unk11C) {
  Owner* owner = unk9C->unk11C->unk1C;
  if (owner) owner->vtable->add(owner);
  if (!text) { text = *(const wchar_t**)&owner->unk1C; count = owner->unk1C.FUN_00985120(); }
  else if (count == -1) count = FUN_0091F8A0(text);
  if (unk9C->unk110 && unk9C->unk10->FUN_009884B0() + count > unk9C->unk110)
   { unsigned limit = unk9C->unk110; count = limit - unk9C->unk10->FUN_009884B0(); }
  unk9C->unk10->FUN_0098CD20(text, owner->unk38, count, 1, owner->unk10, *(int*)((char*)unk9C->unk10 + 0x20));
  owner->FUN_00998DD0(DAT_00ADEF14, -1);
  unsigned pos = owner->unk38 + count;
  owner->FUN_00998E30(pos);
  unk9C->unk11C->FUN_00999880(pos, 0);
  FUN_00927440();
  owner->vtable->release(owner, 0);
 }
}


