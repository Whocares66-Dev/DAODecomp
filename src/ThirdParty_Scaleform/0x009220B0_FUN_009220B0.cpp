extern int DAT_00ADEF14;
typedef void (__thiscall *RetainFn)(void*);
typedef void (__fastcall *ReleaseFn)(void*, int);
struct Functions { RetainFn retain; ReleaseFn release; };
struct Data { int unk0; int unk4; Functions* unk8; void FUN_00998DD0(int*, int); };
struct Inner { char pad0[0x1c]; Data* unk1C; };
struct Outer { char pad0[0x11c]; Inner* unk11C; };
struct Result { char pad0[0x9ca]; char unk9CA; };

class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Result* v16();
 char pad4[0x98]; Outer* unk9C;
 void FUN_009220B0();
};
// Retains the associated object while updating its state and marking the returned object.
// FUNCTION: 0x009220B0
void GFxEditTextCharacter::FUN_009220B0() {
 Inner* p = unk9C->unk11C;
 if (p) {
  Data* d = p->unk1C;
  if (d) d->unk8->retain(d);
  d->FUN_00998DD0(&DAT_00ADEF14, -1);
  Result* r = v16();
  if (r) r->unk9CA = 1;
  if (d) d->unk8->release(d, 0);
 }
}

