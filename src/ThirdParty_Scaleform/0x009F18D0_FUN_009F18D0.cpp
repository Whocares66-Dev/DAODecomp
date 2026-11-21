struct Data {
 int unk0; char pad4[0x60]; short unk64, unk66, unk68, unk6A; int unk6C, unk70, unk74, unk78;
 __declspec(noinline) void FUN_009F0F80();
 void FUN_009F1170(int);
 void FUN_009F1500(int,int,int,int,int);
 void FUN_009F18D0(int,int,int,int);
};
void __fastcall FUN_009F0F00(Data*);
__declspec(noinline) void Data::FUN_009F0F80() { unk0 = unk0; }
// Computes grid spacing and processes the requested axes.
// FUNCTION: 0x009F18D0
void Data::FUN_009F18D0(int a,int b,int c,int d) {
 unk70 = b ? unk0 / b : 1;
 unk74 = a ? unk0 / a : 1;
 unk78 = (unk0 / unk74) * unk74;
 if (a || b) {
  FUN_009F0F00(this);
  FUN_009F0F80();
  if (a && unk6A > unk66) {
   FUN_009F1170(2);
   FUN_009F1500(2,unk74,(unk6A-unk66)/3+unk66,c,d);
  }
  if (b && unk6A > unk66) {
   FUN_009F1170(1);
   FUN_009F1500(1,unk70,(unk68-unk64)/3+unk64,0,0);
  }
 }
}

