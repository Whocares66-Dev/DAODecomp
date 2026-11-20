#include <windows.h>
#pragma optimize("s", on)
extern int DAT_00C16120;
extern long DAT_00C15640;
extern void* PTR_DAT_00C15C48;
extern "C" int _use_encode_pointer();
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" void __addlocaleref(void*);
struct PTD { char pad0[0x14]; int unk14; char pad18[0x44]; void* unk5C; char pad60[8]; long* unk68; void* unk6C; int unk70; char pad74[0x54]; char unkC8; char padC9[0x82]; char unk14B; char pad14C[0xac]; FARPROC unk1F8; FARPROC unk1FC; };
// FUNCTION: 0x008EE182
void _initptd(PTD* p, void* locale) {
 HMODULE mod = GetModuleHandleA("KERNEL32.DLL");
 p->unk5C = &DAT_00C16120;
 p->unk14 = 1;
 if (mod && _use_encode_pointer()) {
  p->unk1F8 = GetProcAddress(mod, "EncodePointer");
  p->unk1FC = GetProcAddress(mod, "DecodePointer");
 }
 p->unk70 = 1;
 p->unkC8 = 'C';
 p->unk14B = 'C';
 p->unk68 = &DAT_00C15640;
 InterlockedIncrement(&DAT_00C15640);
 _lock(12);
 __try {
  p->unk6C = locale;
  if (!locale) p->unk6C = PTR_DAT_00C15C48;
  __addlocaleref(p->unk6C);
 } __finally { _unlock(12); }
}
