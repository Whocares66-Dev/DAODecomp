class GLock { public: int opaque; void Lock(); void Unlock(); };
class Item { public: int opaque[3]; void FUN_004172D0(int value); };
class Waiter { public: int pad0[0x10]; int value40; char pad44[0xa0]; GLock lock; char padE8[0x10]; Item first; Item second; int value110; void FUN_00917260(int first, int second); void FUN_00918CF0(); };
// FUNCTION: 0x00918CF0
void Waiter::FUN_00918CF0() { lock.Lock(); first.FUN_004172D0(value40); second.FUN_004172D0(value40); value110 = 0; lock.Unlock(); FUN_00917260(value40, 2); }
