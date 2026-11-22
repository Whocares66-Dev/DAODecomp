// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
extern int DAT_00c16798, DAT_00c1679c, DAT_00c167a0, DAT_00c167a4, DAT_00c167a8, DAT_00c167ac;
struct Words { unsigned long v[3]; };
struct LDBL12 { unsigned short lo; unsigned long mid; unsigned long hi; unsigned short exp; };
__forceinline void shift(Words &w,int n) {
 int i,n1,n2,mask,carry_from_left;
 volatile int carry_to_right;
 n1=n/32; n2=n%32; mask=~(0xffffffffUL<<n2);
 carry_from_left=0;
 for(i=0;i<3;i++) {
  carry_to_right=w.v[i]&mask;
  w.v[i] >>= n2;
  w.v[i] |= carry_from_left;
  carry_from_left=carry_to_right << (32-n2);
 }
 for(i=2;i>=0;i--) {if(i>=n1) w.v[i]=w.v[i-n1];else w.v[i]=0;}
}
__forceinline int addword(unsigned long x,unsigned long y,unsigned long *sum) {
 unsigned long r; int carry=0;
 r=x+y; if(r<x || r<y) carry++;
 *sum=r; return carry;
}
__forceinline int increment(Words &w,int nbit) {
 int nl=nbit/32,nb=31-nbit%32;
 unsigned long one=1UL<<nb; int carry;
 carry=addword(w.v[nl],one,&w.v[nl]);
 nl--;
 for(;nl>=0 && carry;nl--) carry=addword(w.v[nl],1UL,&w.v[nl]);
 return carry;
}
__forceinline int tailzero(Words &w,int nbit) {
 int nl=nbit/32,nb=31-nbit%32;
 unsigned long mask=~(0xffffffffUL<<nb);
 if(w.v[nl]&mask) return 0;
 nl++;
 for(;nl<3;nl++) if(w.v[nl]) return 0;
 return 1;
}
__forceinline int roundbits(Words &w,int precision) {
 int i,rndbit,nl,nb;
 unsigned long rndmask;
 int nbit;
 int retval=0;
 nbit=precision-1; rndbit=nbit+1;
 nl=rndbit/32; nb=31-rndbit%32;
 rndmask=1UL<<nb;
 if((w.v[nl]&rndmask) && !tailzero(w,rndbit)) retval=increment(w,nbit);
 w.v[nl] &= 0xffffffffUL<<nb;
 for(i=nl+1;i<3;i++) w.v[i]=0;
 return retval;
}
__forceinline void zero(Words &w) {for(int i=0;i<3;i++) w.v[i]=0;}
// Converts a 12-byte extended floating-point value to float and returns its conversion status.
// FUNCTION: 0x00904225
int __cdecl _ld12tof(const unsigned char *input, unsigned *output) {
 int exponent=(*(const unsigned short *)(input+10)&0x7fff)-0x3fff;
 unsigned sign=(*(const unsigned short *)(input+10) & 0x8000);
 Words w; w.v[0]=*(const unsigned *)(input+6); w.v[1]=*(const unsigned *)(input+2); w.v[2]=*(const unsigned short *)input<<16;
 int status; unsigned bexp;
 if(exponent==-0x3fff) {bexp=0; for(int i=0;i<3;i++) if(w.v[i]) {zero(w);status=2;goto done;}status=0;}
 else { int oldExponent=exponent; Words original=w; int carry=roundbits(w,DAT_00c167a0); if(carry) ++exponent;
  if(exponent<DAT_00c1679c-DAT_00c167a0) {zero(w); bexp=0; status=2;}
  else if(exponent<=DAT_00c1679c) { int amount=DAT_00c1679c-oldExponent; w=original; shift(w,amount); roundbits(w,DAT_00c167a0); shift(w,DAT_00c167a4+1); bexp=0; status=2; }
  else if(exponent>=DAT_00c16798) {zero(w);w.v[0]|=0x80000000; shift(w,DAT_00c167a4); bexp=DAT_00c16798+DAT_00c167ac; status=1;}
  else {bexp=exponent+DAT_00c167ac; w.v[0]&=0x7fffffff; shift(w,DAT_00c167a4); status=0;}
 }
done:
 unsigned long msw=w.v[0] | (bexp<<(31-DAT_00c167a4)) | (sign?0x80000000:0);
 if(DAT_00c167a8==64) {output[1]=msw; output[0]=w.v[1];} else if(DAT_00c167a8==32) output[0]=msw;
 return status;
}

