struct State { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Entry { char pad[0x40]; char *begin; char *end; };
struct Manager { Entry* FUN_00439C00(void*); };
struct Service { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual Manager* f15(); };
extern Service* DAT_00C1D9E4;
State* FUN_0041E260();
__forceinline bool ready() { return FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4); }
// Counts entries associated with the object when the service is in an allowed state.
// FUNCTION: 0x0043A260
int __fastcall FUN_0043A260(char* self) {
    if (!ready()) return -1;
    Manager* manager = DAT_00C1D9E4->f15();
    Entry* entry = manager->FUN_00439C00(self + 4);
    if (entry) return (entry->end - entry->begin) / 0x88;
    return 0;
}
