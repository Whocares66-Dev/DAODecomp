class GFILEFile {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual int vf38(int, int);
    int FUN_0041C660();
};
// Returns the file length while restoring the original position.
// FUNCTION: 0x0041C660
int GFILEFile::FUN_0041C660() {
    int pos = vf10();
    if (pos >= 0) {
        vf38(0, 2);
        int end = vf10();
        vf38(pos, 0);
        return end;
    }
    return -1;
}
