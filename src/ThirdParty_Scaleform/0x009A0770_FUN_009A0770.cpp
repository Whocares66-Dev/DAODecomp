extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Data {
    char pad0[0x10];
    unsigned* unk10;
    unsigned short unk14;
    short unk16, unk18;
    unsigned short unk1A, unk1C;
    char pad1E[2];
    unsigned unk20, unk24;
    unsigned char unk28;
    char pad29;
    unsigned short flags;
};
// Hashes the fields selected by the flags.
// FUNCTION: 0x009A0770
unsigned __stdcall FUN_009A0770(Data* x) {
 unsigned short flags=x->flags;
 unsigned hash=0;
 if (((unsigned char)(flags >> 6) & 1) && x->unk10) {
  _ReadWriteBarrier(); unsigned n=*x->unk10*4+4; unsigned *p=x->unk10;
  hash=0x1505;
  while(n>0) { unsigned c=((unsigned char*)p)[--n]; hash=hash*0x1003f+c; }
 }
 if ((unsigned char)(flags >> 1) & 1) hash ^= x->unk14;
 if ((unsigned char)(flags >> 2) & 1) hash ^= x->unk16 << 8;
 if ((unsigned char)(flags >> 3) & 1) hash ^= x->unk18 << 12;
 if ((unsigned char)(flags >> 4) & 1) hash ^= x->unk1A << 16;
 if ((unsigned char)(flags >> 5) & 1) hash ^= x->unk1C << 18;
 unsigned f=x->unk20; unsigned v=(unsigned)(((unsigned char)(flags >> 7) & 1) && x->unk28);
 return (((flags << 8) | f)*2 | (unsigned char)v) ^ (x->unk24 << 10) ^ hash;
}
