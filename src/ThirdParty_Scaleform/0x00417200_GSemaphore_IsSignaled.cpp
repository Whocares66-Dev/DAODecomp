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
};

// FUNCTION: 0x00417200
bool GSemaphore::IsSignaled() const {
    return ((FUN_00417030_Type*)this)->GetDifference() > 0;
}
