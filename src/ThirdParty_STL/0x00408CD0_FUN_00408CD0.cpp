class FUN_00408CD0_object {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(void*);
    void* FUN_00408CD0(void* value);
};

// Calls the virtual function at slot 3 and returns its argument.
// FUNCTION: 0x00408CD0
void* FUN_00408CD0_object::FUN_00408CD0(void* value)
{
    volatile int unk = 0;
    slot3(value);
    return value;
}
