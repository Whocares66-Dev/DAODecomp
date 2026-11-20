struct Unknown {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(int);
    int FUN_00408B00(int);
};
// Calls the virtual function at slot 0x14 and returns its argument.
// FUNCTION: 0x00408B00
int Unknown::FUN_00408B00(int value) {
    volatile int tmp = 0;
    vf14(value);
    return value;
}
