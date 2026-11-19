// Candidate for 0x00A2CCC0 CRules::GetInt.

class C2DASource {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual bool GetIntByRowId(unsigned int row, unsigned int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

// FUNCTION: 0x00A2CCC0
bool CRules::GetInt(unsigned int table, unsigned int row, unsigned int column, int* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetIntByRowId(row, column, out);
    }
    return false;
}
