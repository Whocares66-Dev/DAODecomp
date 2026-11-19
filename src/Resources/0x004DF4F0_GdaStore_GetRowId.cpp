// Stand-in for the object held at GdaStore+0x30 (its class name is not known).
class GdaStoreBackend {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned int vf6(unsigned int key);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool vf14(int row, unsigned int id, int* value);
};

class C2DASource;

class GdaStore {
public:
    int pad0[12];
    GdaStoreBackend* unk30;
    C2DASource* FindTable(unsigned int tableId);
    ~GdaStore();
    bool GetRowId(int row, int* value);
};

// FUNCTION: 0x004DF4F0
bool GdaStore::GetRowId(int row, int* value)
{
    if (unk30 == 0)
        return false;
    unsigned int id = unk30->vf6(0x66fbc936);
    return unk30->vf14(row, id, value);
}
