class GAcquireInterface {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
};
class GMutex {
public:
    int unk0[5];
    GAcquireInterface unk14;
};
class GMutex_AreadyLockedAcquireInterface {
public:
    int unk0;
    GMutex* unk4;
    void FUN_00418130();
};
// Forwards the acquire interface's third virtual operation.
// FUNCTION: 0x00418130
void GMutex_AreadyLockedAcquireInterface::FUN_00418130()
{
    unk4->unk14.vfunction2();
}
