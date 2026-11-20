struct Pair { int a,b; };
class GFxStub {
public:
 unsigned FUN_009884B0();
 bool FUN_0098A530(int*, int*, unsigned);
 void FUN_0098C6F0(int, int, int, int, int);
 void Forward(Pair, int);
};
__forceinline bool lookup(GFxStub* p, int* x, int* y, unsigned n) { return p->FUN_0098A530(x,y,n); }
class ScaleformUnknown {
public:
 virtual void vf0();
 virtual void vf4(int);
 char pad4[12];
 GFxStub* volatile unk10;
 char pad14[0x13a];
 unsigned char unk14E;
 void FUN_00990F30(int, int);
};
// Forwards the arguments with the last available pair, then notifies slot 1.
// FUNCTION: 0x00990F30
void ScaleformUnknown::FUN_00990F30(int a, int b) {
 int x, y;
 unsigned n = unk10->FUN_009884B0();
 if (n > 0 && lookup(unk10, &x, &y, n-1)) {
  unk10->FUN_0098C6F0(a,b,~(unk14E >> 3) & 1,x,y);
  vf4(6);
  return;
 }
 Pair pair; pair.b=b; pair.a=a;
 int flag=~(unk14E >> 3) & 1;
 unk10->Forward(pair,flag);
 vf4(6);
}


