#include <intrin.h>
struct GFxTextParagraphFormat {
 char pad[0x10];
 unsigned* unk10;
 unsigned short unk14;
 short unk16, unk18;
 unsigned short unk1A, unk1C;
 char pad1E[2];
 int unk20, unk24;
 unsigned char unk28, pad29;
 union { struct { unsigned short flag0:1, flag1:1, flag2:1, flag3:1, flag4:1, flag5:1, flag6:1, flag7:1, flag8:1; }; unsigned short flagBits; };
 template<int N> __forceinline bool Get() const { bool v = (flagBits >> N) & 1;  return v; }
 GFxTextParagraphFormat(const GFxTextParagraphFormat&);
 void FUN_009A0890(unsigned*);
 GFxTextParagraphFormat* FUN_009A08C0(GFxTextParagraphFormat*, const GFxTextParagraphFormat*);
};
// Copies a format and applies fields present in a second format.
// FUNCTION: 0x009A08C0
GFxTextParagraphFormat* GFxTextParagraphFormat::FUN_009A08C0(GFxTextParagraphFormat* out, const GFxTextParagraphFormat* src) {
 out->GFxTextParagraphFormat::GFxTextParagraphFormat(*this);
 if (src->flag0) { int v = src->unk20; out->flag0 = 1; out->unk20 = v; }
 if (src->Get<7>()) { int v = src->unk28 != 0; out->flag7 = 1; out->unk28 = v; }
 if (src->Get<1>()) { unsigned short v = src->unk14; out->flag1 = 1; out->unk14 = v; }
 if (src->Get<2>()) { int v = src->unk16; _ReadWriteBarrier(); out->flag2 = 1; out->unk16 = v; }
 if (src->Get<3>()) { int v = src->unk18; _ReadWriteBarrier(); out->flag3 = 1; out->unk18 = v; }
 if (src->Get<4>()) { unsigned short v = src->unk1A; out->flag4 = 1; out->unk1A = v; }
 if (src->Get<5>()) { unsigned short v = src->unk1C; out->flag5 = 1; out->unk1C = v; }
 if (src->Get<6>()) { unsigned* v = src->unk10; _ReadWriteBarrier(); out->FUN_009A0890(v); }
 if (src->flag8) { int v = src->unk24; out->flag8 = 1; out->unk24 = v; }
 return out;
}



