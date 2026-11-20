struct FeslPacket {
    int pad[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};
struct FeslInterface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C();
    virtual void f50(); virtual void f54(); virtual void f58(FeslPacket*, const char*, const char*);
};
// Initializes a packet with identifiers and submits it through an interface.
// FUNCTION: 0x00429080
void __stdcall FUN_00429080(FeslPacket* p, int a, int b, int c, FeslInterface* iface, int d) {
    p->FUN_0041FE20();
    p->unk18 = 0x55504c41;
    p->unk28 = 3;
    p->FUN_00424580("LID", a);
    p->FUN_00424580("GID", b);
    p->FUN_00424580("PID", c);
    p->FUN_00424580("HMO", d);
    iface->f58(p, "P-", "");
}
