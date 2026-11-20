struct Header { int unk0; unsigned int limit; };
struct Cursor { Header* unk0; int unk4; unsigned int index; int pad0c[3]; int unk18; int unk1c; void FUN_009DC2D0(int unused); };
__declspec(noinline) char __fastcall FUN_009DC020(Cursor* p) { return !(p->index < p->unk0->limit && p->unk1c != 0); }
__declspec(noinline) void __fastcall FUN_009DC0B0(Cursor* p);
// Forwards to the cursor helpers, invoking the second when the predicate is false.
// FUNCTION: 0x009DC2D0
void Cursor::FUN_009DC2D0(int unused) { if (!FUN_009DC020(this)) FUN_009DC0B0(this); }
