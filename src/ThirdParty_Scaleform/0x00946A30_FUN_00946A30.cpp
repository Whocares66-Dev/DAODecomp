struct ScaleformObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    int pad[7];
    unsigned char state;
    void FUN_00944C90();
    void FUN_00946A30();
};


// Repeats the wrapped operation until its state changes from 3.
// FUNCTION: 0x00946A30
void ScaleformObject::FUN_00946A30() {
    if (state != 1) {
        do {
            FUN_00944C90();
        } while (state == 3);
    }
}

