struct Entry { char data[0x88]; };
struct Result { char pad[0x40]; Entry* first; Entry* last; };
struct Lookup { Result* FUN_00439C00(void*); };
struct Service { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual Lookup* f3c(); };
extern Service* DAT_00C1D9E4;
// Looks up the object key and counts its entries.
// FUNCTION: 0x0043A1C0
int __fastcall FUN_0043A1C0(char* object) {
    Lookup* lookup = DAT_00C1D9E4->f3c();
    Result* result = lookup->FUN_00439C00(object + 4);
    if (result) return result->last - result->first;
    return 0;
}
