unsigned int __fastcall FUN_004188F0(volatile long* value, void*, unsigned int mask);
class GThread {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual int Run();
    int pad04[5];
    volatile long unk18;
    int pad1C[3];
    int unk28;
    bool Suspend();
    void FUN_00418BA0();
};
// Suspends a flagged thread, clears the flag, and stores the result of Run.
// FUNCTION: 0x00418BA0
void GThread::FUN_00418BA0() {
    if (unk18 & 8) {
        Suspend();
        ((unsigned int (__thiscall *)(volatile long*, unsigned int))FUN_004188F0)(&unk18, -9);
    }
    unk28 = Run();
}

