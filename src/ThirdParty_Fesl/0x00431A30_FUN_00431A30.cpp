#include <string.h>
struct FUN_004424B0 {
 int data[6];
 FUN_004424B0(int,int,int,int) throw();
 
};
struct FeslService {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
 virtual void f40(); virtual void f44(); virtual void* f48();
};
extern FeslService* volatile DAT_00C1D9E4;
void __fastcall FUN_004424E0(FUN_004424B0*);
struct Arg { int value; };
void __fastcall FUN_004437C0(void*, Arg, Arg, Arg, Arg);
__forceinline Arg arg(int x) { Arg a = {x}; return a; }
struct FUN_00431A30 {
 char pad0[0x84]; char unk84[0x80];
 void run(const char*, int, int, int);
};
__forceinline void Forward(FeslService* svc, FUN_004424B0* p, int b, int c, int a) { FUN_004437C0(svc->f48(), arg((int)p), arg(b), arg(c), arg(a)); }
__forceinline void CopyName(char* dst, const char* name) { if (!name) *dst = 0; else strncpy(dst, name, 0x80); }
// Copies a name and forwards the remaining arguments through the service.
// FUNCTION: 0x00431A30
void FUN_00431A30::run(const char* name, int a, int b, int c) {
 CopyName(unk84, name);
 int storage[6];
 FUN_004424B0* temp = (FUN_004424B0*)storage;
 temp->FUN_004424B0::FUN_004424B0(0,0,0,0);
 Forward(DAT_00C1D9E4, temp, b, c, a);
 FUN_004424E0(temp);
}






