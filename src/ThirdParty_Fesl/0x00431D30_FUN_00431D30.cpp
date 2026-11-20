struct InterfaceA { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual void f98(); };
struct InterfaceB { virtual void f00(); virtual void f04(int, int); };
extern InterfaceA* DAT_00C1DA20;
struct FeslObject { int unk0; InterfaceB* unk4; void FUN_00431D30(); };
// Calls the global interface, then sends values 7 and 0 to the interface at offset 4.
// FUNCTION: 0x00431D30
void FeslObject::FUN_00431D30() { DAT_00C1DA20->f98(); unk4->f04(7, 0); }
