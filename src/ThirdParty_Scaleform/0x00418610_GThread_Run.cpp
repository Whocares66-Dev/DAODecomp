class GThread {
public:
    virtual int Run();
    char pad4[0x2c];
    int (__cdecl *unk30)(GThread*, void*);
    void* unk34;
};

// FUNCTION: 0x00418610
int GThread::Run()
{
    if (unk30)
        return unk30(this, unk34);
    return 0;
}
