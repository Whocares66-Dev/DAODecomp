// Candidate for 0x004DF580 GdaStore::FindTable.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
}

class C2DASource;

class GdaStoreBackend {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned int vf6(unsigned int key);
    virtual int vf7(unsigned int tableId);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool vf14(int row, unsigned int id, int* value);
};

class GdaStore {
public:
    int pad0[10];
    C2DASource** tableSlots;
    int tableSlotCount;
    GdaStoreBackend* unk30;
    C2DASource* FindTable(unsigned int tableId);
    bool GetRowWorksheet(int row, void* text);
};

// FUNCTION: 0x004DF580
C2DASource* GdaStore::FindTable(unsigned int tableId)
{
    int row = unk30->vf7(tableId);
    if (row == -1)
        return 0;
    if (row < 0 || tableSlots[row] == 0) {
        std::wstring a;
        std::wstring b;
        if (!GetRowWorksheet(row, &b))
            return 0;
    }
    return tableSlots[row];
}
