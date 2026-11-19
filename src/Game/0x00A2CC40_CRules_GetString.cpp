// Candidate for 0x00A2CC40 CRules::GetString.

class C2DASource {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual bool GetStringByRowId(unsigned int a, unsigned int b, void* c);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

// FUNCTION: 0x00A2CC40
bool CRules::GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c)
{
    C2DASource* table = gdaStore->FindTable(tableId);
    if (table != 0) {
        return table->GetStringByRowId(a, b, c);
    }
    return false;
}
