class GFile {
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
    virtual int vf24(int);
};

class GDelegatedFile {
public:
    int FUN_0041B990(int);
    char pad0[0x10];
    GFile* GFileConstants;
};

// Forwards the call to the delegated file's virtual method.
// FUNCTION: 0x0041B990
int GDelegatedFile::FUN_0041B990(int x)
{
    return GFileConstants->vf24(x);
}



