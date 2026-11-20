struct ScaleformThing { int pad0[28]; ScaleformThing* unk70; int pad74[6]; volatile unsigned char flags8C; char pad8D[0x1a8-0x8d]; int unk1A8; int pad1AC; ScaleformThing* unk1B0; bool FUN_00967F80(); bool FUN_00966E00(); };
// Checks the flag and forwards to the selected object when available.
// FUNCTION: 0x00967F80
bool ScaleformThing::FUN_00967F80() {
 if (unk1A8 < 0) { unsigned char b = flags8C >> 4; if (b & 1) { ScaleformThing* p = unk1B0 ? unk1B0 : unk70; if (p) return p->FUN_00966E00(); } }
 return false;
}
