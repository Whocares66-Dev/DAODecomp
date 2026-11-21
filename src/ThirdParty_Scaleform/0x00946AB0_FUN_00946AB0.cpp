struct Input { int unk0; unsigned char *unk4; int pad[6]; float unk20; };
struct State { unsigned char *unk0; int unk4, unk8, unkC, unk10, unk14, unk18; short *unk1C; int *unk20; float unk24; };
extern int DAT_00B4C0E4[];
// Reads a packed data header and initializes its decoding state.
// FUNCTION: 0x00946AB0
State* __fastcall FUN_00946AB0(State *s, void *, Input *in) {


 s->unk0 = in->unk4; s->unk4 = 0; s->unk24 = in->unk20; unsigned char *p = s->unk0; s->unk18 = 1;
 if (!p) { s->unk8=0; s->unk14=0; s->unk1C=0; s->unk20=0; return s; }
 unsigned char b=*p;
 if (b & 1) {
  s->unk8=((b>>1)&3)+1;
  s->unk14=(b>>3)&15;
  s->unk1C=(short *)((unsigned)(p+5)&~1);
  s->unkC=*s->unk1C++;
  s->unk10=*s->unk1C++;
  return s;
 }
 unsigned size=(b&8)?4:2;
 unsigned char n=(b>>1)&3;
 if (!n) { s->unk8=0; return s; }
 unsigned addr=(((unsigned)(p+n)&~(n-1))+size+DAT_00B4C0E4[n]*3-1)&~(size-1);
 s->unk8=b>>4;
 if (size==2) {
  s->unk1C=(short*)addr;
  if (!s->unk8) s->unk8=*(unsigned short*)s->unk1C++;
  s->unkC=*s->unk1C++;
  s->unk10=*s->unk1C++;
  s->unk14=*(unsigned short*)s->unk1C++;
  s->unk20=0;
 } else {
  s->unk20=(int*)addr;
  if (!s->unk8) s->unk8=*s->unk20++;
  s->unkC=*s->unk20++;
  s->unk10=*s->unk20++;
  s->unk14=*s->unk20++;
  s->unk1C=0;
 }
 return s;
}

