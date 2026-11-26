// Candidate for 0x004DF530 GdaStore::GetRowWorksheet.

class GdaBackend {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void* vfn6(unsigned int id);
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual bool vfn12(int row, void* worksheet, void* text);
};

class GdaStore {
public:
    int pad0[12];
    GdaBackend* backend;   // +0x30

    bool GetRowWorksheet(int row, void* text);
};

// FUNCTION: 0x004DF530
bool GdaStore::GetRowWorksheet(int row, void* text)
{
    if (backend == 0)
        return false;
    void* ws = backend->vfn6(0xabd5a48d);
    return backend->vfn12(row, ws, text);
}
