// Candidate for 0x0090CFC0 FUN_0090CFC0.
struct GFxFile;
struct GFxFileTable { void* a; void (__fastcall *release)(GFxFile*, int); };
struct GFxFile {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int IsError();
    int unk4;
    GFxFileTable* table;
};
struct GFxLog { char pad[0x14]; };

void FUN_0090C4A0(char* p, int value, int arg);

struct GFxFileOpener {
    virtual void v0();
    virtual GFxFile* OpenFile(const char* name);
    GFxFile* OpenFileChecked(const char* name, GFxLog* log);
};

// FUNCTION: 0x0090CFC0
GFxFile* GFxFileOpener::OpenFileChecked(const char* name, GFxLog* log)
{
    GFxFile* f = OpenFile(name);
    if (f && !f->IsError())
        return f;
    if (log)
        FUN_0090C4A0((char*)log + 0x14, (int)"Error: GFxLoader failed to open '%s'\n", (int)name);
    if (f)
        f->table->release(f, 0);
    return 0;
}
