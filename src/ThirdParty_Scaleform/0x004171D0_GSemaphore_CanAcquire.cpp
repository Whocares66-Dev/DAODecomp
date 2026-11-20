class FUN_00417030_Type {
public:
    int pad[6];
    int unk18;
    int unk1C;
    int GetDifference();
};

class GSemaphore {
public:
    int pad0[5];
    int GetDifference() const;
    virtual bool IsSignaled() const;
    virtual bool CanAcquire();
};

// FUNCTION: 0x004171D0
bool GSemaphore::CanAcquire() {
    return ((FUN_00417030_Type*)((char*)this - 0x14))->GetDifference() > 0;
}
