struct Edge { int values[4]; int count; };
struct Stream {
 int unk0; unsigned unk4, unk8; int unkC, unk10, unk14; unsigned unk18; short* unk1C; int* unk20;
 void FUN_00945CE0(Edge* out);
};
// Reads a compressed sequence of two or four integers.
// FUNCTION: 0x00945CE0
void Stream::FUN_00945CE0(Edge* out) {
 if (unk4 >= unk8) return;
 int* p = out->values;
 if (unk1C) {
 if (unk18 > 0x8000) { unk14 = *unk1C++; unk18 = 1; }
 if (unk18 & unk14) {
 *p++ = *unk1C; ++unk1C;
 *p++ = *unk1C; ++unk1C;
 *p++ = *unk1C; ++unk1C;
 *p++ = *unk1C; ++unk1C;
 } else {
 *p++ = *unk1C; ++unk1C;
 *p++ = *unk1C; ++unk1C;
 }
 ++unk4; unk18 <<= 1; out->count = p - out->values; return;
 }
 else {
 if (!unk18) { unk14 = *unk20++; unk18 = 1; }
 if (unk18 & unk14) {
 *p++ = *unk20; ++unk20;
 *p++ = *unk20; ++unk20;
 *p++ = *unk20; ++unk20;
 *p++ = *unk20; ++unk20;
 } else {
 *p++ = *unk20; ++unk20;
 *p++ = *unk20; ++unk20;
 }
 ++unk4; unk18 <<= 1; out->count = p - out->values; return;
 }
}
