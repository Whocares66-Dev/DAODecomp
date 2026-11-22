#include <intrin.h>
#pragma intrinsic(_WriteBarrier)
class FUN_0095E070_Data {
public:
 unsigned FUN_0095E2B0(unsigned, unsigned char*) const;
 unsigned FUN_0095F9A0(unsigned, int*) const;
};
// Decodes a packed edge into its type and signed coordinates.
// FUNCTION: 0x0095F9A0
unsigned FUN_0095E070_Data::FUN_0095F9A0(unsigned pos, int* out) const {
 unsigned char b[11];
 unsigned result = FUN_0095E2B0(pos,b);
 switch(b[0]&15) {
 case 0: out[0]=0; out[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 1: out[0]=0; out[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 2: out[0]=1; out[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 3: out[0]=1; out[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 4: out[0]=2; out[1]=((signed char)(b[1]<<6)|(b[0]>>2))>>2; out[2]=(signed char)b[1]>>2; break;
 case 5: out[0]=2; out[1]=((signed char)(b[1]<<2)<<2)|(b[0]>>4); out[2]=(b[1]>>6)|((signed char)b[2]<<2); break;
 case 6: out[0]=2; out[1]=(((signed char)(b[2]<<6)<<2)|b[1])<<4|(b[0]>>4); out[2]=(b[2]>>2)|((signed char)b[3]<<6); break;
 case 7: out[1]=(((signed char)(b[2]<<2)<<6)|b[1])<<4|(b[0]>>4); out[0]=2; out[2]=(((signed char)b[4]<<8)|b[3])<<2|(b[2]>>6); break;
 case 8: out[1]=((signed char)(b[1]<<7)|(b[0]>>1))>>3; out[2]=(signed char)(b[1]<<2)>>3; out[0]=3; out[3]=((b[1]>>3)|(signed char)(b[2]<<5))>>3; *(volatile int*)&out[4]=(signed char)b[2]>>3; break;
 case 9: out[1]=((signed char)(b[1]<<5)|(b[0]>>3))>>1; out[2]=((b[1]>>2)|(signed char)(b[2]<<6))>>1; out[0]=3; out[3]=((b[2]>>1)|(signed char)(b[3]<<7))>>1; *(volatile int*)&out[4]=(signed char)b[3]>>1; break;
 case 10: out[1]=((signed char)(b[1]<<3)<<1)|(b[0]>>4); out[2]=((signed char)(b[2]<<2)<<1)|(b[1]>>5); out[3]=((signed char)(b[3]<<1)<<1)|(b[2]>>6); out[0]=3; *(volatile int*)&out[4]=(b[3]>>7)|((signed char)b[4]<<1); break;
 case 11: out[1]=((signed char)(b[1]<<1)<<3)|(b[0]>>4); out[2]=(((signed char)(b[3]<<6)<<2)|b[2])<<1|(b[1]>>7); out[3]=((signed char)(b[4]<<3)<<3)|(b[3]>>2); out[0]=3; out[4]=(b[4]>>5)|((signed char)b[5]<<3); break;
 case 12: out[1]=(((signed char)(b[2]<<7)<<1)|b[1])<<4|(b[0]>>4); out[2]=((signed char)(b[3]<<2)<<5)|(b[2]>>1); out[3]=(((signed char)(b[5]<<5)<<3)|b[4])<<2|(b[3]>>6); out[0]=3; *(volatile int*)&out[4]=(b[5]>>3)|((signed char)b[6]<<5); break;
 case 13: out[1]=(((signed char)(b[2]<<5)<<3)|b[1])<<4|(b[0]>>4); out[2]=(((signed char)(b[4]<<6)<<2)|b[3])<<5|(b[2]>>3); out[3]=(((signed char)(b[6]<<7)<<1)|b[5])<<6|(b[4]>>2); out[0]=3; *(volatile int*)&out[4]=(b[6]>>1)|((signed char)b[7]<<7); break;
 case 14: out[0]=3; out[1]=(((signed char)(b[2]<<3)<<5)|b[1])<<4|(b[0]>>4); out[2]=(((signed char)(b[4]<<2)<<6)|b[3])<<3|(b[2]>>5); out[3]=(((signed char)(b[6]<<1)<<7)|b[5])<<2|(b[4]>>6); *(volatile int*)&out[4]=((((signed char)b[8]<<8)|b[7])<<1)|(b[6]>>7); break;
 case 15: out[1]=(((signed char)(b[2]<<1)<<7)|b[1])<<4|(b[0]>>4); out[2]=((((signed char)(b[5]<<6)<<2)|b[4])<<8|b[3])<<1|(b[2]>>7); out[3]=(((signed char)(b[7]<<3)<<5)|b[6])<<6|(b[5]>>2); out[0]=3; *(volatile int*)&out[4]=((((signed char)b[9]<<8)|b[8])<<3)|(b[7]>>5); break;
 }
 return result;
}

