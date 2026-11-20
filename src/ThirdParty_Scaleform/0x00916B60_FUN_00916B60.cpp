class GZLibFile {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(int, int);
    void FUN_00916B60(int value);
};

// Forwards the value to the virtual operation with mode 1.
// FUNCTION: 0x00916B60
void GZLibFile::FUN_00916B60(int value)
{
    vf38(value, 1);
}
