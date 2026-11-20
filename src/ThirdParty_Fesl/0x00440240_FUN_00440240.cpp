struct FeslOwner { int pad0[41]; int* first; int* last; void FUN_00440240(int value); };
// FUNCTION: 0x00440240
void FeslOwner::FUN_00440240(int value) {
 int* p = first; int* end = last;
 if (p == end) return;
 do { if (*p == value) { *p = 0; return; } ++p; } while (p != end);
}
