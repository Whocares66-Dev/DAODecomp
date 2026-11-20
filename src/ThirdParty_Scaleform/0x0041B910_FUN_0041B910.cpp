class GFile {
public:
    virtual void vf0();
    virtual int vf1();
};

class GDelegatedFile {
public:
    char pad0[0x10];
    GFile* pFile;
    int vfunction2();
};

// FUNCTION: 0x0041B910
int GDelegatedFile::vfunction2()
{
    return pFile->vf1();
}
