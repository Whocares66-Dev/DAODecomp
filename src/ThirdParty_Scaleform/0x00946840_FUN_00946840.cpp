struct ScaleformState {
 char pad[12]; int x0,y0,x1,y1; char pad1[24]; unsigned char bits;
 void FUN_00946840(int x,int y,unsigned n);
};
// Updates coordinates and the number of bits required to encode them.
// FUNCTION: 0x00946840
void ScaleformState::FUN_00946840(int x,int y,unsigned n) {
 unsigned char old = bits;
 x1=x; x0=x; y1=y; y0=y;
 if(n>old) { bits=(unsigned char)n; return; }
 if(n==0) {
 unsigned a; if (x==0) a=0; else { if(x<0) x=-x; a=x*2; }
 unsigned b; if (y==0) b=0; else { if(y<0) y=-y; b=y*2; }
 unsigned v=a|b; unsigned r;
 if(v<0x8000) {
  if(v<0x80) {
   if(v<8) { if(v<2) r=(v<1) ? 0 : 1; else r=(v<4) ? 2 : 3; }
   else if(v<0x20) r=(v<0x10) ? 4 : 5; else r=(v<0x40) ? 6 : 7;
  } else if(v<0x800) { if(v<0x200) r=(v<0x100) ? 8 : 9; else r=(v<0x400) ? 10 : 11; }
  else if(v<0x2000) r=(v<0x1000) ? 12 : 13; else r=(v<0x4000) ? 14 : 15;
 } else if(v<0x800000) {
  if(v<0x80000) { if(v<0x20000) r=(v<0x10000) ? 16 : 17; else r=(v<0x40000) ? 18 : 19; }
  else if(v<0x200000) r=(v<0x100000) ? 20 : 21; else r=(v<0x400000) ? 22 : 23;
 } else if(v<0x8000000) { if(v<0x2000000) r=(v<0x1000000) ? 24 : 25; else r=(v<0x4000000) ? 26 : 27; }
 else if(v<0x20000000) r=(v<0x10000000) ? 28 : 29; else if(v<0x40000000) r=30; else r=(v<0x80000000) ? 31 : 32;
 unsigned char result=(unsigned char)r; if (old >= result) result=old; bits=result;
 }
}



