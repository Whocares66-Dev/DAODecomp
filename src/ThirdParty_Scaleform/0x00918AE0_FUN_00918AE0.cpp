class WaiterSub { public: void FUN_00918390(int arg); };
class Waiter { public: char pad0[0x24]; WaiterSub sub; char pad25[0x4F]; int value74; void FUN_00917260(int first, int second); void FUN_00918AE0(int arg); };

// FUNCTION: 0x00918AE0
void Waiter::FUN_00918AE0(int arg) { sub.FUN_00918390(arg); FUN_00917260(value74, 1); }
