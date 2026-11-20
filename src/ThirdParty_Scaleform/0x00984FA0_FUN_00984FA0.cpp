struct GMemory { static void __stdcall Free(void*); };
struct T984FA0 { void* data; int unk4; int unk8; void Clear(int); };
// Clears the three-word allocation record after freeing its data pointer.
// FUNCTION: 0x00984FA0
void T984FA0::Clear(int) { GMemory::Free(data); data = 0; unk8 = 0; unk4 = 0; }
