// Candidate for 0x00A2CC80 CRules::GetFloat. Check: python tools/daocheck.py <this file>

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
    virtual bool GetFloatByRowId(unsigned int row, unsigned int column, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

// FUNCTION: 0x00A2CC80
bool CRules::GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetFloatByRowId(row, column, out);
    }
    return false;
}
