struct Inner { void FUN_009265F0(int, void*); };
struct Wrapper { Inner* unk0; int unk4; void Forward(void* p); };
// FUNCTION: 0x00927110
void Wrapper::Forward(void* p) { unk0->FUN_009265F0(unk4 + 1, p); }
