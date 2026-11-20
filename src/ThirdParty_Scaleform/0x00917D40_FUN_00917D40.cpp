class GLock { public: int unk0, unk4; void* volatile unk8; int unkC, unk10; void Lock(); void Unlock(); };
struct Tail { int pad[7]; void* next; };
struct Ctx { int pad0[4]; Tail* tail; int reset14; int pad18[3]; GLock lock24; int pad38; int reset3c; int pad40[3]; GLock lock4c; int pad60[3]; int flags; int pad70[10]; unsigned char flag98; void FUN_00917D40(); };
void __fastcall FUN_009172A0(void* self);
// FUNCTION: 0x00917D40
void Ctx::FUN_00917D40() {
 lock24.Lock(); reset3c = 0; lock24.Unlock();
 lock4c.Lock(); reset14 = 0; lock4c.Unlock();
 if ((flags & 0xf) <= 1) flag98 = 1;
 FUN_009172A0(tail->next);
}
