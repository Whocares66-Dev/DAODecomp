typedef struct { unsigned FUN_0095E230(unsigned, unsigned char*) const; unsigned FUN_0095F3D0(unsigned, int*) const; } Unnamed;
// Decodes a packed set of signed values.
// FUNCTION: 0x0095F3D0
unsigned Unnamed::FUN_0095F3D0(unsigned pos, int* p) const {
 unsigned char b[10];
 unsigned r=FUN_0095E230(pos,b);
 switch(b[0]&15) {
 case 0: p[0]=0; p[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 1: p[0]=0; p[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 2: p[0]=1; p[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 3: p[0]=1; p[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 4: p[0]=2; p[1]=((signed char)(b[1]<<6)|(b[0]>>2))>>2; p[2]=(signed char)b[1]>>2; break;
 case 5: p[0]=2; p[1]=((signed char)(b[1]<<2)<<2)|(b[0]>>4); p[2]=(b[1]>>6)|((signed char)b[2]<<2); break;
 case 6: p[0]=2; p[1]=(((signed char)(b[2]<<6)<<2)|b[1])<<4|(b[0]>>4); p[2]=(b[2]>>2)|((signed char)b[3]<<6); break;
 case 7: p[1]=(((signed char)(b[2]<<2)<<6)|b[1])<<4|(b[0]>>4); p[0]=2; p[2]=((((signed char)b[4]<<8)|b[3])<<2)|(b[2]>>6); break;
 case 8: p[1]=((signed char)(b[1]<<7)|(b[0]>>1))>>3; p[2]=(signed char)(b[1]<<2)>>3; p[0]=3; p[3]=((b[1]>>3)|(signed char)(b[2]<<5))>>3; p[4]=(signed char)b[2]>>3; break;
 case 9: p[1]=((signed char)(b[1]<<5)|(b[0]>>3))>>1; p[2]=((b[1]>>2)|(signed char)(b[2]<<6))>>1; p[0]=3; p[3]=((b[2]>>1)|(signed char)(b[3]<<7))>>1; p[4]=(signed char)b[3]>>1; break;
 case 10: p[0]=3; p[1]=((signed char)(b[1]<<3)<<1)|(b[0]>>4); p[2]=((signed char)(b[2]<<2)<<1)|(b[1]>>5); p[3]=((signed char)(b[3]<<1)<<1)|(b[2]>>6); p[4]=(b[3]>>7)|((signed char)b[4]<<1); break;
 case 11: p[0]=3; p[1]=((signed char)(b[1]<<1)<<3)|(b[0]>>4); p[2]=(((signed char)(b[3]<<6)<<2)|b[2])<<1|(b[1]>>7); p[3]=((signed char)(b[4]<<3)<<3)|(b[3]>>2); p[4]=(b[4]>>5)|((signed char)b[5]<<3); break;
 case 12: p[0]=3; p[1]=(((signed char)(b[2]<<7)<<1)|b[1])<<4|(b[0]>>4); p[2]=((signed char)(b[3]<<2)<<5)|(b[2]>>1); p[3]=(((signed char)(b[5]<<5)<<3)|b[4])<<2|(b[3]>>6); p[4]=(b[5]>>3)|((signed char)b[6]<<5); break;
 case 13: p[0]=3; p[1]=(((signed char)(b[2]<<5)<<3)|b[1])<<4|(b[0]>>4); p[2]=(((signed char)(b[4]<<6)<<2)|b[3])<<5|(b[2]>>3); p[3]=(((signed char)(b[6]<<7)<<1)|b[5])<<6|(b[4]>>2); p[4]=(b[6]>>1)|((signed char)b[7]<<7); break;
 case 14: p[0]=3; p[1]=(((signed char)(b[2]<<3)<<5)|b[1])<<4|(b[0]>>4); p[2]=(((signed char)(b[4]<<2)<<6)|b[3])<<3|(b[2]>>5); p[3]=(((signed char)(b[6]<<1)<<7)|b[5])<<2|(b[4]>>6); p[4]=((((signed char)b[8]<<8)|b[7])<<1)|(b[6]>>7); break;
 case 15: p[0]=3; p[1]=(((signed char)(b[2]<<1)<<7)|b[1])<<4|(b[0]>>4); p[2]=(((((signed char)(b[5]<<6)<<2)|b[4])<<8)|b[3])<<1|(b[2]>>7); p[3]=(((signed char)(b[7]<<3)<<5)|b[6])<<6|(b[5]>>2); p[4]=((((signed char)b[9]<<8)|b[8])<<3)|(b[7]>>5); break;
 }
 return r;
}





