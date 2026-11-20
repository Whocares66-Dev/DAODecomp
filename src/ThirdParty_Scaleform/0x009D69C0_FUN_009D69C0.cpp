// Tracks an item during nested calls through two virtual interfaces.
// FUNCTION: 0x009D69C0
void __fastcall FUN_009D69C0(int* self, void*, int* item) {
 int* r = *(int**)(*self + 0x14);
 (*(void (__thiscall **)(int*, int))(*r + 0x68))(r, self[0x11] != 0);
 if ((unsigned)self[0x11] < 64) self[self[0x11] + 0x12] = (int)item;
 ++self[0x11]; ++self[0x10]; ++self[0xf];
 (*(void (__thiscall **)(int*, int))(*r + 0x28))(r, (*(int (__thiscall **)(int*))(*item + 0x10))(item));
 (*(void (__thiscall **)(int*, int*))(*item + 0x60))(item, self);
 (*(void (__thiscall **)(int*))(*r + 0x2c))(r);
 --self[0xf];
 (*(void (__thiscall **)(int*))(*r + 0x6c))(r);
}
