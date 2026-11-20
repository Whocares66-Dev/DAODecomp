class GFile {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual int vf44(int);
};
class GDelegatedFile {
public:
    char pad0[0x10];
    GFile* file;
    int FUN_0041BA20(int x);
};
// Delegates the virtual operation at slot 0x44 to the underlying file.
// FUNCTION: 0x0041BA20
int GDelegatedFile::FUN_0041BA20(int x) { return file->vf44(x); }


