// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
// FUNCTION: 0x008FC637
int _wchartodigit(unsigned short c) {
 int base;

 if (c >= 0x30) {
  if (c < 0x3a) return c - 0x30;
  if (c < 0xff10) {
   if (c < 0x660) return -1;
   if (c < 0x66a) return c - 0x660;
   if (c < 0x6f0) return -1;
   if (c < 0x6fa) return c - 0x6f0;
   if (c < 0x966) return -1;
   if (c < 0x970) return c - 0x966;
   if (c < 0x9e6) return -1;
   if (c < 0x9f0) return c - 0x9e6;
   if (c < 0xa66) return -1;
   if (c < 0xa70) return c - 0xa66;
   if (c < 0xae6) return -1;
   if (c < 0xaf0) return c - 0xae6;
   if (c < 0xb66) return -1;
   if (c < 0xb70) return c - 0xb66;
   if (c < 0xc66) return -1;
   if (c < 0xc70) return c - 0xc66;
   if (c < 0xce6) return -1;
   if (c < 0xcf0) return c - 0xce6;
   if (c < 0xd66) return -1;
   if (c < 0xd70) return c - 0xd66;
   if (c < 0xe50) return -1;
   if (c < 0xe5a) return c - 0xe50;
   if (c < 0xed0) return -1;
   if (c < 0xeda) return c - 0xed0;
   if (c < 0xf20) return -1;
   if (c < 0xf2a) return c - 0xf20;
   if (c < 0x1040) return -1;
   if (c < 0x104a) return c - 0x1040;
   if (c < 0x17e0) return -1;
   if (c < 0x17ea) return c - 0x17e0;
   if (c < 0x1810) return -1;
   base = 0x1810;
   if (c < 0x181a) goto digit;
  } else { base = 0xff10; if (c < 0xff1a) goto digit; }

 }
 return -1;
digit:
 return c - base;
}
