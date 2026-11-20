class GAcquireInterface {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
};
class GMutex {
public:
    int pad0[5];
    GAcquireInterface unk14;
};
class GMutex_AreadyLockedAcquireInterface {
public:
    virtual void vf00();
    GMutex* unk4;
    void FUN_00418150();
};
// Delegates to the acquire interface at offset 0x14 of the mutex.
// FUNCTION: 0x00418150
void GMutex_AreadyLockedAcquireInterface::FUN_00418150() {
    unk4->unk14.vf10();
}
