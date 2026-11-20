struct Pair { int unk0; int unk4; };
struct Range { int unk0; int unk4; int Check(Pair* param_1); };
// FUNCTION: 0x0091FAE0
int Range::Check(Pair* param_1) { return !(param_1->unk4 + param_1->unk0 - 1 < unk0 || unk4 + unk0 - 1 < param_1->unk0); }
