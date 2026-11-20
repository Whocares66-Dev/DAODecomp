void FUN_009866A0();
struct FUN_00986CD0 { unsigned short* current; unsigned short* next; unsigned short* end; unsigned value; bool special; void Update(); };
// FUNCTION: 0x00986CD0
void FUN_00986CD0::Update() { unsigned short* p = next; *(unsigned short**)this = p; if (special && *p == 0x26) { ::FUN_009866A0(); return; } if (p < end) { value = *p; next = p + 1; } }
