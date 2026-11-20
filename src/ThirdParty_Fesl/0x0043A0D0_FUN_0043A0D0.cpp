bool __fastcall FUN_00436F30(char* self);
class FeslState {
public:
 virtual void f0();
 virtual void f1();
 virtual int f2();
};
FeslState* FUN_0041E260();
class FeslEntry {
public:
 char pad[0x64];
 int unk64;
};
class FeslGroup {
public:
 FeslEntry* FUN_00439AD0(char*);
};
class FeslManager {
public:
 FeslGroup* FUN_00439C00(char*);
};
class FeslService {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
 virtual void f12(); virtual void f13(); virtual void f14(); virtual FeslManager* f15();
};
extern FeslService* DAT_00C1D9E4;
// Resolves the named group and entry and copies its value.
// FUNCTION: 0x0043A0D0
void __fastcall FUN_0043A0D0(char* self) {
 if (!FUN_00436F30(self) && FUN_0041E260()) {
  if (FUN_0041E260()->f2() == 5) return;
  if (FUN_0041E260()->f2() == 4) return;
 }
 FeslManager* manager = DAT_00C1D9E4->f15();
 FeslGroup* group = manager->FUN_00439C00(self + 4);
 if (group) {
  FeslEntry* entry = group->FUN_00439AD0(self + 0x24);
  if (entry) *(int*)(self + 0x44) = entry->unk64;
 }
}

