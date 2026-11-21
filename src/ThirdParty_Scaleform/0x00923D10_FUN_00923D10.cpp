struct Data;
void* __fastcall FUN_00922390(Data*);
struct Owner;
struct VTable { void (__thiscall *addref)(Owner*); void (__fastcall *release)(Owner*, int); };
struct Owner {
 int unk0, unk4; VTable* unk8;
 void FUN_009987A0(void*);
 void FUN_00998DD0(const wchar_t*, int);
 void Set(int);
};
struct Stub { unsigned int GetDword_0x20(); Owner* FUN_0099AD00(); };
struct Context { char pad[0x11c]; Stub* unk11C; };
struct Result { char pad[0x9ca]; char unk9CA; };
struct GFxEditTextCharacter {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
 virtual Result* f40();
 char pad[0x98]; Context* unk9C; char padA0[0x4c]; Data* unkEC;
 void FUN_00923D10();
};
extern const wchar_t DAT_00adef14[];
// Creates and initializes the associated text object and marks its result dirty.
// FUNCTION: 0x00923D10
void GFxEditTextCharacter::FUN_00923D10() {
 if (unk9C->unk11C) {
  Owner* p = unk9C->unk11C->FUN_0099AD00();
  if (p) p->unk8->addref(p);
  if (unkEC) { void* v = FUN_00922390(unkEC); if (v) p->FUN_009987A0(v); }
  p->FUN_00998DD0(DAT_00adef14, -1);
  p->Set(unk9C->unk11C->GetDword_0x20());
  Result* r = f40();
  if (r) r->unk9CA = 1;
  if (p) p->unk8->release(p, 0);
 }
}
