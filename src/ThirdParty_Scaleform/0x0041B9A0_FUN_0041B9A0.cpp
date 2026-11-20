class GFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int vfunction11(void* a, void* b);
};

class GDelegatedFile {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual int vfunction11(void* a, void* b);
    char pad[0xc];
    GFile* pFile;
};

// FUNCTION: 0x0041B9A0
int GDelegatedFile::vfunction11(void* a, void* b)
{
    return pFile->vfunction11(a, b);
}
