class GFILEFile {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34();
    virtual int vf38(int, int);
    // Forwards the first and third arguments to the preceding virtual method.
    __int64 FUN_00916BC0(int a, int b, int c);
};
// FUNCTION: 0x00916BC0
__int64 GFILEFile::FUN_00916BC0(int a, int b, int c) {
    return vf38(a, c);
}
