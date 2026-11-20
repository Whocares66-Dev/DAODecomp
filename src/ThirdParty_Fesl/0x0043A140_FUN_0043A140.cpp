struct FeslObject { virtual void f0(); virtual void f1(); virtual int f2(); };
struct FeslEntry { char pad[0x68]; };
struct FeslGroup { FeslEntry* FUN_00439AD0(char*); };
struct FeslManager { FeslGroup* FUN_00439C00(char*); };
struct FeslRoot { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual FeslManager* f15(); };
extern FeslRoot* DAT_00C1D9E4;
extern FeslObject* FUN_0041E260();
bool __fastcall FUN_00436F30(char*);
// Resolves a stored entry when the current state permits it.
// FUNCTION: 0x0043A140
char* __fastcall FUN_0043A140(char* self) {
 if (!FUN_0041E260()) goto fail;
 if (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4) goto valid;
fail:
 return 0;
valid:
 if (FUN_00436F30(self)) {
  FeslManager* manager = DAT_00C1D9E4->f15();
  FeslGroup* group = manager->FUN_00439C00(self + 4);
  if (!group) return 0;
  FeslEntry* entry = group->FUN_00439AD0(self + 0x24);
  if (!entry) return 0;
  return (char*)entry + 0x68;
 }
 return self + 0x58;
}
