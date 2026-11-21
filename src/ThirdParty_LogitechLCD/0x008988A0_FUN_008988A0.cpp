#include <string.h>
struct lgLcdConnectContextW { char data[0x14]; int connection; };
unsigned long __stdcall lgLcdConnectW(lgLcdConnectContextW*);
unsigned long __stdcall FUN_00908FF7(int,int,int);
int __stdcall FUN_00909010(int,int,void*);
class FUN_008988A0_Class {
public:
 virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21(int); virtual void v22(int);
 char pad04[0x80]; int unk84, unk88; char pad8c[0x14]; lgLcdConnectContextW unka0; char padb8[0x10]; int unkc8, unkcc;
 int FUN_008988A0(int, int);
};
// Connects if needed, updates the connection and handles the result.
// FUNCTION: 0x008988A0
int FUN_008988A0_Class::FUN_008988A0(int a,int b) {
 char data[0x224];
 if (unk84 == -1) {
  if (lgLcdConnectW(&unka0)) return 0;
  unk84 = unka0.connection; unk88 = -1;
 }
 FUN_00908FF7(unk84,a,b);
 memset(data,0,sizeof(data));
 int result = FUN_00909010(unk84,0,data);
 if (result != 0) {
  if (result != 0x103) { v21(unk88); v22(unk84); return 0; }
  FUN_00908FF7(unk84,unkc8,unkcc); return 0;
 }
 FUN_00908FF7(unk84,unkc8,unkcc); return 1;
}
