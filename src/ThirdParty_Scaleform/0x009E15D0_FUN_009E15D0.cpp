typedef void (*Callback)();
extern void FUN_009E1130();
extern void FUN_009E1020();
extern void FUN_009E1200();
extern void FUN_009E12E0();
extern void FUN_009E1350(void*, int, int, int, int, void*, int, int, int, int, Callback);
// Dispatches a scaling operation according to its pixel format.
// FUNCTION: 0x009E15D0
void FUN_009E15D0(void* a, int b, int c, int d, void* e, int f, int g, int h, unsigned i) {
 if (b > 0 && c > 0 && f > 0 && g > 0) {
  switch(i) {
   case 0: FUN_009E1350(a,b,c,d,3,e,f,g,h,3,FUN_009E1130); break;
   case 1: FUN_009E1350(a,b,c,d,4,e,f,g,h,4,FUN_009E1020); break;
   case 2: FUN_009E1350(a,b,c,d,4,e,f,g,h,3,FUN_009E1200); break;
   case 3: FUN_009E1350(a,b,c,d,1,e,f,g,h,1,FUN_009E12E0); break;
  }
 }
}
